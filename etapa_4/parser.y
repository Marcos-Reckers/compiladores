%{
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "asd.h"
#include "errors.h"
#include "symtab.h"

int yylex(void);
void yyerror (char const *mensagem);
extern asd_tree_t *arvore; /* raiz global da AST definida em main.c */

/* Contexto da função atual para checar retornos */
static data_type_t g_current_function_type = TYPE_UNDEFINED;
static char *g_current_function_name = NULL;
extern int yylineno;
extern int yylex_destroy(void);
static void semantic_die(int code);
/* Helpers locais para modularizar ações semânticas comuns */
#ifndef VALOR_LEXICO_FWD
#define VALOR_LEXICO_FWD
typedef struct valor_lexico_s valor_lexico_t; /* forward decl para protótipos */
typedef struct arglist_s arglist_t;           /* forward decl para protótipos */
#endif
#define RESULT_SAME_AS_LEFT (-1)
static asd_tree_t *mk_binop_equal(const char *error_op, const char *node_label,
                                  asd_tree_t *lhs, asd_tree_t *rhs,
                                  int result_when_equal);
static asd_tree_t *mk_unary(const char *label, asd_tree_t *child);
/* Variáveis/declarações */
static void declare_variable_or_die(const char *name, int line, data_type_t type);
/* Atribuição */
static asd_tree_t *build_assignment_node_or_die(valor_lexico_t idtok, asd_tree_t *expr);
/* Uso de identificador como variável (em expressão) */
static asd_tree_t *make_id_var_node_or_die_expr(valor_lexico_t idtok);
/* Chamada de função */
static asd_tree_t *build_call_node_or_die(valor_lexico_t idtok, void *args_ptr);
/* Lista de argumentos */
static arglist_t *arglist_new(asd_tree_t *expr);
static arglist_t *arglist_prepend(asd_tree_t *expr, arglist_t *tail);
static void arglist_free(arglist_t *al);
/* If/else checagem */
static void ensure_same_dtype_or_die_if_blocks(asd_tree_t *a, asd_tree_t *b);
/* Função: início/fim */
static void function_begin(valor_lexico_t idtok, data_type_t ret_type, void *params_ptr);
static asd_tree_t *function_end(asd_tree_t *body);
%}

%code requires {
  #include "asd.h"
  #include <stddef.h>
  #include "symtab.h" /* para data_type_t */
  typedef struct valor_lexico_s {
      int linha;     /* número da linha do lexema */
      int tipo;      /* 0: identificador, 1: literal */
      char *valor;   /* cópia do lexema (strdup de yytext) */
  } valor_lexico_t;

  typedef struct arglist_s {
      asd_tree_t *node; /* nó da 1a expressão (encadeada) */
      int count;
      int *types; /* vetor com count elementos do tipo data_type_t */
  } arglist_t;
}

%union {
  asd_tree_t *node;         /* nós da AST para não-terminais */
  valor_lexico_t valor_lexico; /* valor léxico para TK_ID e literais */
  int dtype;                /* tipos: TYPE_INT ou TYPE_FLOAT */
  void *ptr;                /* ponteiro genérico para listas (param/args) */
}

%token TK_TIPO
%token TK_VAR
%token TK_SENAO
%token TK_DECIMAL
%token TK_SE
%token TK_INTEIRO
%token TK_ATRIB
%token TK_RETORNA
%token TK_SETA
%token TK_ENQUANTO
%token TK_COM
%token TK_OC_LE
%token TK_OC_GE
%token TK_OC_EQ
%token TK_OC_NE
%token <valor_lexico> TK_ID
%token <valor_lexico> TK_LI_INTEIRO
%token <valor_lexico> TK_LI_DECIMAL
%token TK_ER

%type <node> programa lista_elementos_opt lista_elementos elemento definicao_funcao bloco_comandos lista_comandos_opt lista_comandos comando_simples declaracao_variavel_global declaracao_variavel_local inicializacao_opt literal comando_atribuicao chamada_funcao comando_retorno comando_condicional senao_opt comando_enquanto expressao expressao_or expressao_and expressao_eq expressao_rel expressao_add expressao_mul expressao_unaria expressao_primaria
%type <dtype> tipo
%type <ptr> parametros_opt lista_parametros parametro argumentos_opt lista_argumentos

%define parse.error verbose

%%

programa:
    { symtab_init(); }
    lista_elementos_opt ';'
                            { $$ = $2; arvore = $2; symtab_free_all(); }
  ;

lista_elementos_opt:
    /* vazio */               { $$ = NULL; }
  | lista_elementos           { $$ = $1; }
  ;

lista_elementos:
    elemento                  { $$ = $1; /* será a raiz (1a função) */ }
  | elemento ',' lista_elementos
                              {
                                /* encadeia funções: cada função tem como 1o filho seu 1o comando, e como 2o filho a próxima função */
                                if ($1 == NULL) { $$ = $3; }
                                else if ($3 == NULL) { $$ = $1; }
                                else { asd_add_child($1, $3); $$ = $1; }
                              }
  ;

elemento:
    definicao_funcao          { $$ = $1; }
  | declaracao_variavel_global{ $$ = NULL; /* não faz parte da raiz de funções */ }
  ;

definicao_funcao:
    TK_ID TK_SETA tipo parametros_opt
                              {
                                function_begin($1, (data_type_t)$3, $4);
                              }
    TK_ATRIB bloco_comandos
                              {
                                $$ = function_end($7);
                              }
    ;

tipo:
    TK_DECIMAL                { $$ = TYPE_FLOAT; }
  | TK_INTEIRO                { $$ = TYPE_INT; }
  ;

parametros_opt:
    /* vazio */               { $$ = NULL; }
  | TK_COM lista_parametros   { $$ = $2; }
  | lista_parametros          { $$ = $1; }
  ;

lista_parametros:
    parametro                 { $$ = $1; }
  | lista_parametros ',' parametro
                              { /* concatena */ param_type_t *lst = (param_type_t *)$1; param_type_t *p = (param_type_t *)$3; 
                                if (!lst) $$ = p; else { param_type_t *it = lst; while (it->next) it = it->next; it->next = p; $$ = lst; } }
  ;

parametro:
  TK_ID TK_ATRIB tipo       { /* guardamos apenas o tipo nesta etapa */ param_type_t *one = param_list_single((data_type_t)$3); free($1.valor); $$ = one; }
  ;

bloco_comandos:
  '[' { symtab_push(); } lista_comandos_opt ']'
                { $$ = $3; /* bloco não vira nó; retorna o 1o comando */ symtab_pop(); }
  ;

lista_comandos_opt:
    /* vazio */               { $$ = NULL; }
  | lista_comandos            { $$ = $1; }
  ;

lista_comandos:
    comando_simples           { $$ = $1; }
  | comando_simples lista_comandos
                              {
                                /* constrói lista encadeada de comandos: cada comando aponta para o próximo como um filho adicional */
                                if ($1 == NULL) { $$ = $2; }
                                else { if ($2) asd_add_child($1, $2); $$ = $1; }
                              }
  ;

comando_simples:
    bloco_comandos            { $$ = $1; }
  | declaracao_variavel_local { $$ = $1; }
  | comando_atribuicao        { $$ = $1; }
  | chamada_funcao            { $$ = $1; }
  | comando_retorno           { $$ = $1; }
  | comando_condicional       { $$ = $1; }
  | comando_enquanto          { $$ = $1; }
  ;

/* Declaração de variável global (elemento) - SEM inicialização */
declaracao_variavel_global:
  TK_VAR TK_ID TK_ATRIB tipo {
                                declare_variable_or_die($2.valor, $2.linha, (data_type_t)$4);
                                free($2.valor);
                                $$ = NULL;
                              }
  ;

/* Declaração de variável local (comando simples) - COM inicialização opcional */
declaracao_variavel_local:
    TK_VAR TK_ID TK_ATRIB tipo inicializacao_opt
                              {
                                declare_variable_or_die($2.valor, $2.linha, (data_type_t)$4);
                                if ($5) {
                                  /* checa tipo compatível na inicialização */
                                  if ($5->dtype != (int)$4) {
                                    fprintf(stderr, "Erro de tipo na inicialização da variável '%s' (linha %d): esperado %s, encontrado %s.\n",
                                            $2.valor, $2.linha, type_to_string((data_type_t)$4), type_to_string((data_type_t)$5->dtype));
                                    free($2.valor);
                                    semantic_die(ERR_WRONG_TYPE);
                                  }
                                  asd_tree_t *no = asd_new("com");
                                  no->dtype = (int)$4; /* tipo do comando é o tipo da variável */
                                  asd_tree_t *id = asd_new($2.valor);
                                  id->dtype = (int)$4;
                                  asd_add_child(no, id);
                                  asd_add_child(no, $5); /* literal */
                                  $$ = no;
                                } else {
                                  $$ = NULL; /* sem inicialização não entra na AST */
                                }
                                free($2.valor);
                              }
    ;

inicializacao_opt:
    /* vazio */               { $$ = NULL; }
  | TK_COM literal            { $$ = $2; }
  ;

literal:
    TK_LI_INTEIRO             { asd_tree_t *lit = asd_new($1.valor); lit->dtype = TYPE_INT; $$ = lit; free($1.valor); }
  | TK_LI_DECIMAL             { asd_tree_t *lit = asd_new($1.valor); lit->dtype = TYPE_FLOAT; $$ = lit; free($1.valor); }
  ;

comando_atribuicao:
    TK_ID TK_ATRIB expressao  {
                                $$ = build_assignment_node_or_die($1, $3);
                              }
  ;

chamada_funcao:
    TK_ID '(' argumentos_opt ')'
                              {
                                $$ = build_call_node_or_die($1, $3);
                              }
    ;

argumentos_opt:
    /* vazio */               { $$ = NULL; }
  | lista_argumentos          { $$ = $1; }
  ;

lista_argumentos:
    expressao                 { $$ = arglist_new($1); }
  | expressao ',' lista_argumentos
                              {
                                $$ = arglist_prepend($1, (arglist_t*)$3);
                              }
  ;

comando_retorno:
    TK_RETORNA expressao TK_ATRIB tipo
                              {
                                /* checa compatibilidade com a função atual */
                                if ($2 && (data_type_t)$2->dtype != g_current_function_type) {
                                  fprintf(stderr, "Erro de tipo no retorno (linha %d): esperado %s, encontrado %s.\n",
                                          yylineno, type_to_string(g_current_function_type), type_to_string((data_type_t)$2->dtype));
                                  semantic_die(ERR_WRONG_TYPE);
                                }
                                if ((data_type_t)$4 != g_current_function_type) {
                                  fprintf(stderr, "Erro de tipo declarado no retorno (linha %d): anotado %s, função retorna %s.\n",
                                          yylineno, type_to_string((data_type_t)$4), type_to_string(g_current_function_type));
                                  semantic_die(ERR_WRONG_TYPE);
                                }
                                asd_tree_t *ret = asd_new("retorna");
                                ret->dtype = $2 ? $2->dtype : (int)g_current_function_type;
                                if ($2) asd_add_child(ret, $2);
                                $$ = ret;
                              }
    ;

comando_condicional:
    TK_SE '(' expressao ')' bloco_comandos senao_opt
                              {
                                ensure_same_dtype_or_die_if_blocks($5, $6);
                                asd_tree_t *n = asd_new("se");
                                n->dtype = $3 ? $3->dtype : TYPE_UNDEFINED; /* tipo do if é o tipo da expressão de teste */
                                if ($3) asd_add_child(n, $3);      /* expressão */
                                if ($5) asd_add_child(n, $5);      /* comando quando verdadeiro */
                                if ($6) asd_add_child(n, $6);      /* comando quando falso (opcional) */
                                $$ = n;
                              }
    ;

senao_opt:
    /* vazio */               { $$ = NULL; }
  | TK_SENAO bloco_comandos   { $$ = $2; }
  ;

comando_enquanto:
    TK_ENQUANTO '(' expressao ')' bloco_comandos
                              {
                                asd_tree_t *n = asd_new("enquanto");
                                n->dtype = $3 ? $3->dtype : TYPE_UNDEFINED; /* tipo do while é o tipo da expressão de teste */
                                if ($3) asd_add_child(n, $3);
                                if ($5) asd_add_child(n, $5);
                                $$ = n;
                              }
    ;

/* Expressão com precedência explícita para evitar conflitos */
expressao:
  expressao_or              { $$ = $1; }
  ;

expressao_or:
    expressao_and             { $$ = $1; }
  | expressao_or '|' expressao_and
                              { $$ = mk_binop_equal("|", "|", $1, $3, RESULT_SAME_AS_LEFT); }
    ;

expressao_and:
    expressao_eq              { $$ = $1; }
  | expressao_and '&' expressao_eq
                              { $$ = mk_binop_equal("&", "&", $1, $3, RESULT_SAME_AS_LEFT); }
    ;

expressao_eq:
    expressao_rel             { $$ = $1; }
  | expressao_eq TK_OC_EQ expressao_rel
                              { $$ = mk_binop_equal("==", "==", $1, $3, TYPE_INT); }
  | expressao_eq TK_OC_NE expressao_rel
                              { $$ = mk_binop_equal("!=", "!=", $1, $3, TYPE_INT); }
    ;

expressao_rel:
    expressao_add             { $$ = $1; }
  | expressao_rel '<' expressao_add
                              { $$ = mk_binop_equal("<", "<", $1, $3, TYPE_INT); }
  | expressao_rel '>' expressao_add
                              { $$ = mk_binop_equal(">", ">", $1, $3, TYPE_INT); }
  | expressao_rel TK_OC_LE expressao_add
                              { $$ = mk_binop_equal("<=", "<=", $1, $3, TYPE_INT); }
  | expressao_rel TK_OC_GE expressao_add
                              { $$ = mk_binop_equal(">=", ">=", $1, $3, TYPE_INT); }
    ;

expressao_add:
    expressao_mul             { $$ = $1; }
  | expressao_add '+' expressao_mul
                              { $$ = mk_binop_equal("+", "+", $1, $3, RESULT_SAME_AS_LEFT); }
  | expressao_add '-' expressao_mul
                              { $$ = mk_binop_equal("-", "-", $1, $3, RESULT_SAME_AS_LEFT); }
    ;

expressao_mul:
    expressao_unaria          { $$ = $1; }
  | expressao_mul '*' expressao_unaria
                              { $$ = mk_binop_equal("*", "*", $1, $3, RESULT_SAME_AS_LEFT); }
  | expressao_mul '/' expressao_unaria
                              { $$ = mk_binop_equal("/", "/", $1, $3, RESULT_SAME_AS_LEFT); }
  | expressao_mul '%' expressao_unaria
                              { $$ = mk_binop_equal("%", "%", $1, $3, RESULT_SAME_AS_LEFT); }
    ;

expressao_unaria:
    expressao_primaria        { $$ = $1; }
  | '!' expressao_unaria      { $$ = mk_unary("!", $2); }
  | '+' expressao_unaria      { $$ = mk_unary("+", $2); }
  | '-' expressao_unaria      { $$ = mk_unary("-", $2); }
    ;

expressao_primaria:
    chamada_funcao            { $$ = $1; }
  | literal                   { $$ = $1; }
  | TK_ID                     {
                                $$ = make_id_var_node_or_die_expr($1);
                              }
  | '(' expressao ')'         { $$ = $2; }
    ;

%%

#include <stdio.h>
extern int yylineno;
void yyerror (char const *mensagem) {
  fprintf(stderr, "Erro sintático na linha %d: %s\n", yylineno, mensagem);
}

/* Helpers de modularização (somente neste arquivo) */
static asd_tree_t *mk_binop_equal(const char *error_op, const char *node_label,
                                  asd_tree_t *lhs, asd_tree_t *rhs,
                                  int result_when_equal) {
  asd_tree_t *n = asd_new(node_label);
  if (lhs) asd_add_child(n, lhs);
  if (rhs) asd_add_child(n, rhs);
  if (lhs && rhs) {
    if (lhs->dtype == rhs->dtype) {
      n->dtype = (result_when_equal == RESULT_SAME_AS_LEFT) ? lhs->dtype : result_when_equal;
    } else {
      fprintf(stderr, "Erro de tipo em '%s', linha %d.\n", error_op, yylineno);
      semantic_die(ERR_WRONG_TYPE);
    }
  }
  return n;
}

static asd_tree_t *mk_unary(const char *label, asd_tree_t *child) {
  asd_tree_t *n = asd_new(label);
  if (child) {
    asd_add_child(n, child);
    n->dtype = child->dtype;
  }
  return n;
}

static void declare_variable_or_die(const char *name, int line, data_type_t type) {
  if (symtab_lookup_local(name)) {
    fprintf(stderr, "Erro: variável '%s' redeclarada na linha %d.\n", name, line);
    semantic_die(ERR_DECLARED);
  }
  symtab_insert(name, line, NATURE_VARIABLE, type);
}

static asd_tree_t *build_assignment_node_or_die(valor_lexico_t idtok, asd_tree_t *expr) {
  symtab_entry_t *e = symtab_lookup(idtok.valor);
  if (!e) {
    fprintf(stderr, "Erro: identificador '%s' não declarado (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    semantic_die(ERR_UNDECLARED);
  }
  if (e->nature == NATURE_FUNCTION) {
    fprintf(stderr, "Erro: '%s' é uma função e não pode receber atribuição (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    semantic_die(ERR_FUNCTION);
  }
  if (expr && e->type != (data_type_t)expr->dtype) {
    fprintf(stderr, "Erro de tipo em atribuição para '%s' (linha %d): esperado %s, encontrado %s.\n",
            idtok.valor, idtok.linha, type_to_string(e->type), type_to_string((data_type_t)expr->dtype));
    free(idtok.valor);
    semantic_die(ERR_WRONG_TYPE);
  }
  asd_tree_t *atr = asd_new(":=");
  atr->dtype = (int)e->type;
  asd_tree_t *id = asd_new(idtok.valor);
  id->dtype = (int)e->type;
  asd_add_child(atr, id);
  if (expr) asd_add_child(atr, expr);
  free(idtok.valor);
  return atr;
}

static asd_tree_t *make_id_var_node_or_die_expr(valor_lexico_t idtok) {
  symtab_entry_t *e = symtab_lookup(idtok.valor);
  if (!e) {
    fprintf(stderr, "Erro: identificador '%s' não declarado (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    semantic_die(ERR_UNDECLARED);
  }
  if (e->nature == NATURE_FUNCTION) {
    fprintf(stderr, "Erro: função '%s' usada como variável (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    semantic_die(ERR_FUNCTION);
  }
  asd_tree_t *id = asd_new(idtok.valor);
  id->dtype = (int)e->type;
  free(idtok.valor);
  return id;
}

static arglist_t *arglist_new(asd_tree_t *expr) {
  arglist_t *al = (arglist_t*)calloc(1, sizeof(arglist_t));
  if (!al) return NULL;
  al->node = expr;
  al->count = 1;
  al->types = (int*)calloc(1, sizeof(int));
  if (al->types) al->types[0] = expr ? expr->dtype : TYPE_UNDEFINED;
  return al;
}

static arglist_t *arglist_prepend(asd_tree_t *expr, arglist_t *tail) {
  if (!expr) {
    return tail; /* nada a fazer */
  }
  if (tail && tail->node) asd_add_child(expr, tail->node);
  arglist_t *al = (arglist_t*)calloc(1, sizeof(arglist_t));
  if (!al) { arglist_free(tail); return NULL; }
  al->node = expr;
  int tailc = tail ? tail->count : 0;
  al->count = 1 + tailc;
  al->types = (int*)calloc(al->count, sizeof(int));
  if (!al->types) { free(al); arglist_free(tail); return NULL; }
  al->types[0] = expr ? expr->dtype : TYPE_UNDEFINED;
  for (int i = 0; i < tailc; ++i) al->types[i+1] = tail->types[i];
  if (tail) { free(tail->types); free(tail); }
  return al;
}

static void arglist_free(arglist_t *al) {
  if (!al) return;
  free(al->types);
  free(al);
}

static asd_tree_t *build_call_node_or_die(valor_lexico_t idtok, void *args_ptr) {
  arglist_t *alist = (arglist_t *)args_ptr;
  symtab_entry_t *e = symtab_lookup(idtok.valor);
  if (!e) {
    fprintf(stderr, "Erro: função '%s' não declarada (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    arglist_free(alist);
    semantic_die(ERR_UNDECLARED);
  }
  if (e->nature != NATURE_FUNCTION) {
    fprintf(stderr, "Erro: identificador '%s' não é função (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    arglist_free(alist);
    semantic_die(ERR_VARIABLE);
  }
  int argc = alist ? alist->count : 0;
  if ((size_t)argc < e->n_params) {
    fprintf(stderr, "Erro: faltam argumentos na chamada de '%s' (linha %d). Esperado %zu, encontrado %d.\n",
            idtok.valor, idtok.linha, e->n_params, argc);
    free(idtok.valor);
    arglist_free(alist);
    semantic_die(ERR_MISSING_ARGS);
  }
  if ((size_t)argc > e->n_params) {
    fprintf(stderr, "Erro: argumentos em excesso na chamada de '%s' (linha %d). Esperado %zu, encontrado %d.\n",
            idtok.valor, idtok.linha, e->n_params, argc);
    free(idtok.valor);
    arglist_free(alist);
    semantic_die(ERR_EXCESS_ARGS);
  }
  for (int i = 0; i < argc; ++i) {
    if (alist->types[i] != (int)e->param_types[i]) {
      fprintf(stderr, "Erro: tipo incorreto no argumento %d da chamada de '%s' (linha %d): esperado %s, encontrado %s.\n",
              i+1, idtok.valor, idtok.linha, type_to_string(e->param_types[i]), type_to_string((data_type_t)alist->types[i]));
      free(idtok.valor);
      arglist_free(alist);
      semantic_die(ERR_WRONG_TYPE_ARGS);
    }
  }
  char buf[256];
  snprintf(buf, sizeof(buf), "call %s", idtok.valor);
  asd_tree_t *call = asd_new(buf);
  call->dtype = (int)e->type;
  if (alist && alist->node) asd_add_child(call, alist->node);
  arglist_free(alist);
  free(idtok.valor);
  return call;
}

static void ensure_same_dtype_or_die_if_blocks(asd_tree_t *a, asd_tree_t *b) {
  if (a && b && a->dtype && b->dtype && a->dtype != b->dtype) {
    fprintf(stderr, "Erro de tipo em blocos do if (linha %d): tipos incompatíveis entre os blocos.\n", yylineno);
    semantic_die(ERR_WRONG_TYPE);
  }
}

static void function_begin(valor_lexico_t idtok, data_type_t ret_type, void *params_ptr) {
  /* declaração no escopo global */
  symtab_entry_t *exist = symtab_lookup_local(idtok.valor);
  if (exist) {
    fprintf(stderr, "Erro: identificador '%s' na linha %d já declarado como %s.\n", idtok.valor, idtok.linha,
            exist->nature == NATURE_FUNCTION ? "função" : "variável");
    free(idtok.valor);
    semantic_die(ERR_DECLARED);
  }
  symtab_entry_t *fn = symtab_insert(idtok.valor, idtok.linha, NATURE_FUNCTION, ret_type);
  g_current_function_type = ret_type;
  if (g_current_function_name) { free(g_current_function_name); g_current_function_name = NULL; }
  g_current_function_name = strdup(idtok.valor);
  param_type_t *plist = (param_type_t *)params_ptr;
  if (fn) {
    fn->n_params = param_list_count(plist);
    fn->param_types = param_list_to_array(plist);
  }
  symtab_push();
  param_list_free(plist);
  free(idtok.valor);
}

static asd_tree_t *function_end(asd_tree_t *body) {
  asd_tree_t *func = asd_new(g_current_function_name ? g_current_function_name : "<func>");
  if (body) asd_add_child(func, body);
  symtab_pop();
  if (g_current_function_name) { free(g_current_function_name); g_current_function_name = NULL; }
  g_current_function_type = TYPE_UNDEFINED;
  return func;
}

/* Finaliza o compilador liberando recursos e saindo com o código especificado */
static void semantic_die(int code) {
  /* Libera ASTs já alocados (mesmo sem raiz definida) e as tabelas de símbolos */
  asd_free_all_allocated();
  symtab_free_all();
  yylex_destroy();
  exit(code);
}