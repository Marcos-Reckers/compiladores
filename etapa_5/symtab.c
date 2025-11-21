#include "symtab.h"
#include <stdlib.h>
#include <string.h>

typedef struct sym_node_s
{
  symtab_entry_t entry;
  struct sym_node_s *next;
} sym_node_t;

typedef struct scope_s
{
  sym_node_t *symbols;
  struct scope_s *next;
  int is_global;   /* escopo global? */
  int next_offset; /* acumulador de offsets (locais negativos, globais positivos) */
} scope_t;

static scope_t *g_scope_stack = NULL;

static sym_node_t *sym_create_node(const char *name, int line, symbol_nature_t nature, data_type_t type)
{
  sym_node_t *n = (sym_node_t *)calloc(1, sizeof(sym_node_t));
  if (!n)
    return NULL;
  n->entry.name = strdup(name);
  n->entry.line = line;
  n->entry.nature = nature;
  n->entry.type = type;
  n->entry.n_params = 0;
  n->entry.param_types = NULL;
  n->entry.is_global = 0;
  n->entry.offset = 0;
  n->next = NULL;
  return n;
}

param_type_t *param_list_single(data_type_t t)
{
  param_type_t *p = (param_type_t *)calloc(1, sizeof(param_type_t));
  if (!p)
    return NULL;
  p->type = t;
  p->next = NULL;
  return p;
}

param_type_t *param_list_append(param_type_t *list, data_type_t t)
{
  param_type_t *node = param_list_single(t);
  if (!node)
    return list;
  if (!list)
    return node;
  param_type_t *it = list;
  while (it->next)
    it = it->next;
  it->next = node;
  return list;
}

size_t param_list_count(const param_type_t *list)
{
  size_t n = 0;
  while (list)
  {
    n++;
    list = list->next;
  }
  return n;
}

data_type_t *param_list_to_array(const param_type_t *list)
{
  size_t n = param_list_count(list);
  if (n == 0)
    return NULL;
  data_type_t *arr = (data_type_t *)calloc(n, sizeof(data_type_t));
  if (!arr)
    return NULL;
  for (size_t i = 0; i < n; ++i)
  {
    arr[i] = list->type;
    list = list->next;
  }
  return arr;
}

void param_list_free(param_type_t *list)
{
  while (list)
  {
    param_type_t *n = list->next;
    free(list);
    list = n;
  }
}

void symtab_init(void)
{
  if (g_scope_stack)
    return;
  g_scope_stack = (scope_t *)calloc(1, sizeof(scope_t));
  g_scope_stack->is_global = 1;   /* primeiro escopo é global */
  g_scope_stack->next_offset = 0; /* globais crescem para cima */
}

void symtab_free_all(void)
{
  while (g_scope_stack)
  {
    sym_node_t *sn = g_scope_stack->symbols;
    while (sn)
    {
      sym_node_t *nx = sn->next;
      free(sn->entry.name);
      free(sn->entry.param_types);
      free(sn);
      sn = nx;
    }
    scope_t *nx = g_scope_stack->next;
    free(g_scope_stack);
    g_scope_stack = nx;
  }
}

void symtab_push(void)
{
  scope_t *sc = (scope_t *)calloc(1, sizeof(scope_t));
  sc->next = g_scope_stack;
  sc->is_global = 0;   /* novos escopos são locais por padrão */
  sc->next_offset = 0; /* locais: começamos do 0 e vamos para -4, -8 etc se necessário */
  g_scope_stack = sc;
}

void symtab_pop(void)
{
  if (!g_scope_stack)
    return;
  sym_node_t *sn = g_scope_stack->symbols;
  while (sn)
  {
    sym_node_t *nx = sn->next;
    free(sn->entry.name);
    free(sn->entry.param_types);
    free(sn);
    sn = nx;
  }
  scope_t *nx = g_scope_stack->next;
  free(g_scope_stack);
  g_scope_stack = nx;
}

symtab_entry_t *symtab_insert(const char *name, int line, symbol_nature_t nature, data_type_t type)
{
  if (!g_scope_stack)
    symtab_init();
  for (sym_node_t *it = g_scope_stack->symbols; it; it = it->next)
  {
    if (strcmp(it->entry.name, name) == 0)
    {
      return NULL;
    }
  }
  sym_node_t *node = sym_create_node(name, line, nature, type);
  node->entry.is_global = g_scope_stack->is_global ? 1 : 0;
  node->next = g_scope_stack->symbols;
  g_scope_stack->symbols = node;
  return &node->entry;
}

symtab_entry_t *symtab_lookup_local(const char *name)
{
  if (!g_scope_stack)
    return NULL;
  for (sym_node_t *it = g_scope_stack->symbols; it; it = it->next)
  {
    if (strcmp(it->entry.name, name) == 0)
      return &it->entry;
  }
  return NULL;
}

symtab_entry_t *symtab_lookup(const char *name)
{
  for (scope_t *sc = g_scope_stack; sc; sc = sc->next)
  {
    for (sym_node_t *it = sc->symbols; it; it = it->next)
    {
      if (strcmp(it->entry.name, name) == 0)
        return &it->entry;
    }
  }
  return NULL;
}

const char *type_to_string(data_type_t t)
{
  switch (t)
  {
  case TYPE_INT:
    return "inteiro";
  case TYPE_FLOAT:
    return "decimal";
  default:
    return "<indefinido>";
  }
}

/* Etapa 5: marca escopo atual como global (apenas usado no início) */
void symtab_mark_global_scope(void)
{
  if (!g_scope_stack)
    symtab_init();
  g_scope_stack->is_global = 1;
}

int symtab_is_current_scope_global(void)
{
  if (!g_scope_stack)
    symtab_init();
  return g_scope_stack->is_global;
}

/* Aloca espaço para variável e retorna offset; tamanho fixo 4 (int) nesta etapa simplificada */
int symtab_alloc_var_and_get_offset(symtab_entry_t *e, int size)
{
  if (!e)
    return 0;
  if (!g_scope_stack)
    symtab_init();
  if (e->nature != NATURE_VARIABLE)
    return e->offset; /* só variáveis contam */
  if (e->is_global)
  {
    int off = g_scope_stack->next_offset; /* inicia em 0, cresce positivo */
    e->offset = off;
    g_scope_stack->next_offset += size; /* próximo disponível */
    return off;
  }
  else
  {
    /* locais: vamos usar offsets negativos descendo da base (rfp) */
    g_scope_stack->next_offset -= size;     /* ex: -4, -8, ... */
    e->offset = g_scope_stack->next_offset; /* já negativo */
    return e->offset;
  }
}

int symtab_current_locals_size(void)
{
  if (!g_scope_stack)
    symtab_init();
  /* procura primeiro escopo não global (topo atual se local) */
  scope_t *sc = g_scope_stack;
  if (!sc)
    return 0;
  if (sc->is_global)
    return 0;              /* escopo global não conta aqui */
  return -sc->next_offset; /* next_offset é negativo acumulado */
}

int symtab_current_globals_size(void)
{
  /* o escopo mais baixo da pilha é o global inicial */
  scope_t *last = NULL;
  for (scope_t *sc = g_scope_stack; sc; sc = sc->next)
    last = sc;
  if (!last)
    return 0;
  return last->next_offset; /* acumulado positivo */
}
