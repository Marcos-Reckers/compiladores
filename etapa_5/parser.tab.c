/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 1 "parser.y"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "asd.h"
#include "errors.h"
#include "symtab.h"
#include "iloc.h"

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
/* Helpers simples para geração de código ILOC */
static inline iloc_list_t *node_code(asd_tree_t *n) { if (!n) return NULL; if (!n->code) n->code = iloc_list_new(); return n->code; }
static inline void code_concat_node(iloc_list_t *dst, asd_tree_t *srcNode) {
  if (!dst || !srcNode || !srcNode->code) return;
  iloc_list_concat(dst, srcNode->code);
  srcNode->code = NULL;
}
static inline void ensure_place(asd_tree_t *n) { if (n && !n->place) n->place = iloc_new_temp(); }

#line 128 "parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_TK_TIPO = 3,                    /* TK_TIPO  */
  YYSYMBOL_TK_VAR = 4,                     /* TK_VAR  */
  YYSYMBOL_TK_SENAO = 5,                   /* TK_SENAO  */
  YYSYMBOL_TK_DECIMAL = 6,                 /* TK_DECIMAL  */
  YYSYMBOL_TK_SE = 7,                      /* TK_SE  */
  YYSYMBOL_TK_INTEIRO = 8,                 /* TK_INTEIRO  */
  YYSYMBOL_TK_ATRIB = 9,                   /* TK_ATRIB  */
  YYSYMBOL_TK_RETORNA = 10,                /* TK_RETORNA  */
  YYSYMBOL_TK_SETA = 11,                   /* TK_SETA  */
  YYSYMBOL_TK_ENQUANTO = 12,               /* TK_ENQUANTO  */
  YYSYMBOL_TK_COM = 13,                    /* TK_COM  */
  YYSYMBOL_TK_OC_LE = 14,                  /* TK_OC_LE  */
  YYSYMBOL_TK_OC_GE = 15,                  /* TK_OC_GE  */
  YYSYMBOL_TK_OC_EQ = 16,                  /* TK_OC_EQ  */
  YYSYMBOL_TK_OC_NE = 17,                  /* TK_OC_NE  */
  YYSYMBOL_TK_ID = 18,                     /* TK_ID  */
  YYSYMBOL_TK_LI_INTEIRO = 19,             /* TK_LI_INTEIRO  */
  YYSYMBOL_TK_LI_DECIMAL = 20,             /* TK_LI_DECIMAL  */
  YYSYMBOL_TK_ER = 21,                     /* TK_ER  */
  YYSYMBOL_22_ = 22,                       /* ';'  */
  YYSYMBOL_23_ = 23,                       /* ','  */
  YYSYMBOL_24_ = 24,                       /* '['  */
  YYSYMBOL_25_ = 25,                       /* ']'  */
  YYSYMBOL_26_ = 26,                       /* '('  */
  YYSYMBOL_27_ = 27,                       /* ')'  */
  YYSYMBOL_28_ = 28,                       /* '|'  */
  YYSYMBOL_29_ = 29,                       /* '&'  */
  YYSYMBOL_30_ = 30,                       /* '<'  */
  YYSYMBOL_31_ = 31,                       /* '>'  */
  YYSYMBOL_32_ = 32,                       /* '+'  */
  YYSYMBOL_33_ = 33,                       /* '-'  */
  YYSYMBOL_34_ = 34,                       /* '*'  */
  YYSYMBOL_35_ = 35,                       /* '/'  */
  YYSYMBOL_36_ = 36,                       /* '%'  */
  YYSYMBOL_37_ = 37,                       /* '!'  */
  YYSYMBOL_YYACCEPT = 38,                  /* $accept  */
  YYSYMBOL_programa = 39,                  /* programa  */
  YYSYMBOL_40_1 = 40,                      /* $@1  */
  YYSYMBOL_lista_elementos_opt = 41,       /* lista_elementos_opt  */
  YYSYMBOL_lista_elementos = 42,           /* lista_elementos  */
  YYSYMBOL_elemento = 43,                  /* elemento  */
  YYSYMBOL_definicao_funcao = 44,          /* definicao_funcao  */
  YYSYMBOL_45_2 = 45,                      /* $@2  */
  YYSYMBOL_tipo = 46,                      /* tipo  */
  YYSYMBOL_parametros_opt = 47,            /* parametros_opt  */
  YYSYMBOL_lista_parametros = 48,          /* lista_parametros  */
  YYSYMBOL_parametro = 49,                 /* parametro  */
  YYSYMBOL_bloco_comandos = 50,            /* bloco_comandos  */
  YYSYMBOL_51_3 = 51,                      /* $@3  */
  YYSYMBOL_lista_comandos_opt = 52,        /* lista_comandos_opt  */
  YYSYMBOL_lista_comandos = 53,            /* lista_comandos  */
  YYSYMBOL_comando_simples = 54,           /* comando_simples  */
  YYSYMBOL_declaracao_variavel_global = 55, /* declaracao_variavel_global  */
  YYSYMBOL_declaracao_variavel_local = 56, /* declaracao_variavel_local  */
  YYSYMBOL_inicializacao_opt = 57,         /* inicializacao_opt  */
  YYSYMBOL_literal = 58,                   /* literal  */
  YYSYMBOL_comando_atribuicao = 59,        /* comando_atribuicao  */
  YYSYMBOL_chamada_funcao = 60,            /* chamada_funcao  */
  YYSYMBOL_argumentos_opt = 61,            /* argumentos_opt  */
  YYSYMBOL_lista_argumentos = 62,          /* lista_argumentos  */
  YYSYMBOL_comando_retorno = 63,           /* comando_retorno  */
  YYSYMBOL_comando_condicional = 64,       /* comando_condicional  */
  YYSYMBOL_senao_opt = 65,                 /* senao_opt  */
  YYSYMBOL_comando_enquanto = 66,          /* comando_enquanto  */
  YYSYMBOL_expressao = 67,                 /* expressao  */
  YYSYMBOL_expressao_or = 68,              /* expressao_or  */
  YYSYMBOL_expressao_and = 69,             /* expressao_and  */
  YYSYMBOL_expressao_eq = 70,              /* expressao_eq  */
  YYSYMBOL_expressao_rel = 71,             /* expressao_rel  */
  YYSYMBOL_expressao_add = 72,             /* expressao_add  */
  YYSYMBOL_expressao_mul = 73,             /* expressao_mul  */
  YYSYMBOL_expressao_unaria = 74,          /* expressao_unaria  */
  YYSYMBOL_expressao_primaria = 75         /* expressao_primaria  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   100

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  38
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  38
/* YYNRULES -- Number of rules.  */
#define YYNRULES  77
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  130

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   276


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    37,     2,     2,     2,    36,    29,     2,
      26,    27,    34,    32,    23,    33,     2,    35,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    22,
      30,     2,    31,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    24,     2,    25,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,    28,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   111,   111,   111,   117,   118,   122,   123,   132,   133,
     138,   137,   148,   149,   153,   154,   155,   159,   160,   166,
     170,   170,   175,   176,   180,   181,   197,   198,   199,   200,
     201,   202,   203,   207,   215,   247,   248,   252,   253,   257,
     273,   280,   281,   285,   286,   293,   311,   348,   349,   353,
     383,   387,   388,   393,   394,   399,   400,   402,   407,   408,
     410,   412,   414,   419,   420,   422,   427,   428,   430,   432,
     437,   438,   439,   440,   444,   445,   446,   456
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "TK_TIPO", "TK_VAR",
  "TK_SENAO", "TK_DECIMAL", "TK_SE", "TK_INTEIRO", "TK_ATRIB",
  "TK_RETORNA", "TK_SETA", "TK_ENQUANTO", "TK_COM", "TK_OC_LE", "TK_OC_GE",
  "TK_OC_EQ", "TK_OC_NE", "TK_ID", "TK_LI_INTEIRO", "TK_LI_DECIMAL",
  "TK_ER", "';'", "','", "'['", "']'", "'('", "')'", "'|'", "'&'", "'<'",
  "'>'", "'+'", "'-'", "'*'", "'/'", "'%'", "'!'", "$accept", "programa",
  "$@1", "lista_elementos_opt", "lista_elementos", "elemento",
  "definicao_funcao", "$@2", "tipo", "parametros_opt", "lista_parametros",
  "parametro", "bloco_comandos", "$@3", "lista_comandos_opt",
  "lista_comandos", "comando_simples", "declaracao_variavel_global",
  "declaracao_variavel_local", "inicializacao_opt", "literal",
  "comando_atribuicao", "chamada_funcao", "argumentos_opt",
  "lista_argumentos", "comando_retorno", "comando_condicional",
  "senao_opt", "comando_enquanto", "expressao", "expressao_or",
  "expressao_and", "expressao_eq", "expressao_rel", "expressao_add",
  "expressao_mul", "expressao_unaria", "expressao_primaria", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-56)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int8 yypact[] =
{
     -56,     6,     1,   -56,    -8,     7,    12,   -56,    -9,   -56,
     -56,    39,    19,   -56,     1,    19,   -56,   -56,     3,   -56,
     -56,    10,    44,   -56,    46,   -56,    46,    19,    58,    10,
     -56,    48,   -56,   -56,   -56,     5,    52,    47,    17,    49,
      -2,   -56,    51,   -56,     5,   -56,   -56,   -56,   -56,   -56,
     -56,    65,    17,    53,   -56,   -56,    17,    17,    17,    17,
     -56,   -56,    68,    50,    54,    28,    16,     0,    25,   -56,
     -56,    17,    17,    17,   -56,   -56,    19,    55,    57,   -56,
     -56,   -56,    19,    17,    17,    17,    17,    17,    17,    17,
      17,    17,    17,    17,    17,    17,    59,   -56,    61,   -56,
      62,    67,    48,   -56,   -56,    54,    28,    16,    16,     0,
       0,     0,     0,    25,    25,   -56,   -56,   -56,    48,   -56,
      17,    32,   -56,    76,   -56,   -56,   -56,    48,   -56,   -56
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       2,     0,     4,     1,     0,     0,     0,     5,     6,     8,
       9,     0,     0,     3,     0,     0,    12,    13,    14,     7,
      33,     0,     0,    10,    16,    17,    15,     0,     0,     0,
      19,     0,    18,    20,    11,    22,     0,     0,     0,     0,
       0,    26,     0,    23,    24,    27,    28,    29,    30,    31,
      32,     0,     0,    76,    37,    38,     0,     0,     0,     0,
      75,    74,     0,    50,    51,    53,    55,    58,    63,    66,
      70,     0,     0,    41,    21,    25,     0,     0,     0,    72,
      73,    71,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    39,     0,    42,
      43,    35,     0,    77,    45,    52,    54,    56,    57,    61,
      62,    59,    60,    64,    65,    67,    68,    69,     0,    40,
       0,     0,    34,    47,    49,    44,    36,     0,    46,    48
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -56,   -56,   -56,   -56,    75,   -56,   -56,   -56,   -14,   -56,
      69,    63,   -31,   -56,   -56,    56,   -56,   -56,   -56,   -56,
     -28,   -56,   -24,   -56,   -29,   -56,   -56,   -56,   -56,   -30,
     -56,    11,    13,   -22,   -32,   -26,   -55,   -56
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     6,     7,     8,     9,    28,    18,    23,
      24,    25,    41,    35,    42,    43,    44,    10,    45,   122,
      60,    46,    61,    98,    99,    48,    49,   128,    50,   100,
      63,    64,    65,    66,    67,    68,    69,    70
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      34,    20,    79,    80,    81,     4,     3,    72,    62,    36,
      11,    47,    37,    30,    14,    38,    21,    39,    12,     5,
      47,    22,    77,    40,    73,    16,    78,    17,    22,    33,
      87,    88,    91,    92,    13,    53,    54,    55,   115,   116,
     117,    96,    97,    56,    85,    86,    89,    90,    15,    57,
      58,    54,    55,    27,    59,   109,   110,   111,   112,    93,
      94,    95,   101,   107,   108,   113,   114,    31,   104,    29,
      51,   123,    33,    52,    76,    71,    74,    82,    83,    73,
     121,   127,   102,    84,   103,   120,   118,   124,   119,    19,
      26,   125,    32,   126,   105,     0,   129,   106,     0,     0,
      75
};

static const yytype_int8 yycheck[] =
{
      31,    15,    57,    58,    59,     4,     0,     9,    38,     4,
      18,    35,     7,    27,    23,    10,    13,    12,    11,    18,
      44,    18,    52,    18,    26,     6,    56,     8,    18,    24,
      14,    15,    32,    33,    22,    18,    19,    20,    93,    94,
      95,    71,    72,    26,    16,    17,    30,    31,     9,    32,
      33,    19,    20,     9,    37,    87,    88,    89,    90,    34,
      35,    36,    76,    85,    86,    91,    92,     9,    82,    23,
      18,   102,    24,    26,     9,    26,    25,     9,    28,    26,
      13,     5,    27,    29,    27,    23,    27,   118,    27,    14,
      21,   120,    29,   121,    83,    -1,   127,    84,    -1,    -1,
      44
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    39,    40,     0,     4,    18,    41,    42,    43,    44,
      55,    18,    11,    22,    23,     9,     6,     8,    46,    42,
      46,    13,    18,    47,    48,    49,    48,     9,    45,    23,
      46,     9,    49,    24,    50,    51,     4,     7,    10,    12,
      18,    50,    52,    53,    54,    56,    59,    60,    63,    64,
      66,    18,    26,    18,    19,    20,    26,    32,    33,    37,
      58,    60,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    26,     9,    26,    25,    53,     9,    67,    67,    74,
      74,    74,     9,    28,    29,    16,    17,    14,    15,    30,
      31,    32,    33,    34,    35,    36,    67,    67,    61,    62,
      67,    46,    27,    27,    46,    69,    70,    71,    71,    72,
      72,    72,    72,    73,    73,    74,    74,    74,    27,    27,
      23,    13,    57,    50,    50,    62,    58,     5,    65,    50
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    38,    40,    39,    41,    41,    42,    42,    43,    43,
      45,    44,    46,    46,    47,    47,    47,    48,    48,    49,
      51,    50,    52,    52,    53,    53,    54,    54,    54,    54,
      54,    54,    54,    55,    56,    57,    57,    58,    58,    59,
      60,    61,    61,    62,    62,    63,    64,    65,    65,    66,
      67,    68,    68,    69,    69,    70,    70,    70,    71,    71,
      71,    71,    71,    72,    72,    72,    73,    73,    73,    73,
      74,    74,    74,    74,    75,    75,    75,    75
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     0,     3,     0,     1,     1,     3,     1,     1,
       0,     7,     1,     1,     0,     2,     1,     1,     3,     3,
       0,     4,     0,     1,     1,     2,     1,     1,     1,     1,
       1,     1,     1,     4,     5,     0,     2,     1,     1,     3,
       4,     0,     1,     1,     3,     4,     6,     0,     2,     5,
       1,     1,     3,     1,     3,     1,     3,     3,     1,     3,
       3,     3,     3,     1,     3,     3,     1,     3,     3,     3,
       1,     2,     2,     2,     1,     1,     1,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* $@1: %empty  */
#line 111 "parser.y"
    { symtab_init(); symtab_mark_global_scope(); }
#line 1545 "parser.tab.c"
    break;

  case 3: /* programa: $@1 lista_elementos_opt ';'  */
#line 113 "parser.y"
                            { (yyval.node) = (yyvsp[-1].node); arvore = (yyvsp[-1].node); symtab_free_all(); }
#line 1551 "parser.tab.c"
    break;

  case 4: /* lista_elementos_opt: %empty  */
#line 117 "parser.y"
                              { (yyval.node) = NULL; }
#line 1557 "parser.tab.c"
    break;

  case 5: /* lista_elementos_opt: lista_elementos  */
#line 118 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1563 "parser.tab.c"
    break;

  case 6: /* lista_elementos: elemento  */
#line 122 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); /* será a raiz (1a função) */ }
#line 1569 "parser.tab.c"
    break;

  case 7: /* lista_elementos: elemento ',' lista_elementos  */
#line 124 "parser.y"
                              {
                                if ((yyvsp[-2].node) == NULL) { (yyval.node) = (yyvsp[0].node); }
                                else if ((yyvsp[0].node) == NULL) { (yyval.node) = (yyvsp[-2].node); }
                                else { asd_add_child((yyvsp[-2].node), (yyvsp[0].node)); (yyval.node) = (yyvsp[-2].node); }
                              }
#line 1579 "parser.tab.c"
    break;

  case 8: /* elemento: definicao_funcao  */
#line 132 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1585 "parser.tab.c"
    break;

  case 9: /* elemento: declaracao_variavel_global  */
#line 133 "parser.y"
                              { (yyval.node) = NULL; }
#line 1591 "parser.tab.c"
    break;

  case 10: /* $@2: %empty  */
#line 138 "parser.y"
                              {
                                function_begin((yyvsp[-3].valor_lexico), (data_type_t)(yyvsp[-1].dtype), (yyvsp[0].ptr));
                              }
#line 1599 "parser.tab.c"
    break;

  case 11: /* definicao_funcao: TK_ID TK_SETA tipo parametros_opt $@2 TK_ATRIB bloco_comandos  */
#line 142 "parser.y"
                              {
                                (yyval.node) = function_end((yyvsp[0].node));
                              }
#line 1607 "parser.tab.c"
    break;

  case 12: /* tipo: TK_DECIMAL  */
#line 148 "parser.y"
                              { (yyval.dtype) = TYPE_FLOAT; }
#line 1613 "parser.tab.c"
    break;

  case 13: /* tipo: TK_INTEIRO  */
#line 149 "parser.y"
                              { (yyval.dtype) = TYPE_INT; }
#line 1619 "parser.tab.c"
    break;

  case 14: /* parametros_opt: %empty  */
#line 153 "parser.y"
                              { (yyval.ptr) = NULL; }
#line 1625 "parser.tab.c"
    break;

  case 15: /* parametros_opt: TK_COM lista_parametros  */
#line 154 "parser.y"
                              { (yyval.ptr) = (yyvsp[0].ptr); }
#line 1631 "parser.tab.c"
    break;

  case 16: /* parametros_opt: lista_parametros  */
#line 155 "parser.y"
                              { (yyval.ptr) = (yyvsp[0].ptr); }
#line 1637 "parser.tab.c"
    break;

  case 17: /* lista_parametros: parametro  */
#line 159 "parser.y"
                              { (yyval.ptr) = (yyvsp[0].ptr); }
#line 1643 "parser.tab.c"
    break;

  case 18: /* lista_parametros: lista_parametros ',' parametro  */
#line 161 "parser.y"
                              { param_type_t *lst = (param_type_t *)(yyvsp[-2].ptr); param_type_t *p = (param_type_t *)(yyvsp[0].ptr); 
                                if (!lst) (yyval.ptr) = p; else { param_type_t *it = lst; while (it->next) it = it->next; it->next = p; (yyval.ptr) = lst; } }
#line 1650 "parser.tab.c"
    break;

  case 19: /* parametro: TK_ID TK_ATRIB tipo  */
#line 166 "parser.y"
                            { param_type_t *one = param_list_single((data_type_t)(yyvsp[0].dtype)); free((yyvsp[-2].valor_lexico).valor); (yyval.ptr) = one; }
#line 1656 "parser.tab.c"
    break;

  case 20: /* $@3: %empty  */
#line 170 "parser.y"
      { symtab_push(); }
#line 1662 "parser.tab.c"
    break;

  case 21: /* bloco_comandos: '[' $@3 lista_comandos_opt ']'  */
#line 171 "parser.y"
                { (yyval.node) = (yyvsp[-1].node); symtab_pop(); }
#line 1668 "parser.tab.c"
    break;

  case 22: /* lista_comandos_opt: %empty  */
#line 175 "parser.y"
                              { (yyval.node) = NULL; }
#line 1674 "parser.tab.c"
    break;

  case 23: /* lista_comandos_opt: lista_comandos  */
#line 176 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1680 "parser.tab.c"
    break;

  case 24: /* lista_comandos: comando_simples  */
#line 180 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1686 "parser.tab.c"
    break;

  case 25: /* lista_comandos: comando_simples lista_comandos  */
#line 182 "parser.y"
                              {
                                if ((yyvsp[-1].node) == NULL) { (yyval.node) = (yyvsp[0].node); }
                                else {
                                  if ((yyvsp[0].node)) {
                                    asd_add_child((yyvsp[-1].node), (yyvsp[0].node));
                                    /* Concatena códigos sequenciais */
                                    if ((yyvsp[-1].node)->code && (yyvsp[0].node)->code) { iloc_list_concat((yyvsp[-1].node)->code, (yyvsp[0].node)->code); (yyvsp[0].node)->code = NULL; }
                                    else if (!(yyvsp[-1].node)->code && (yyvsp[0].node)->code) { (yyvsp[-1].node)->code = (yyvsp[0].node)->code; (yyvsp[0].node)->code = NULL; }
                                  }
                                  (yyval.node) = (yyvsp[-1].node);
                                }
                              }
#line 1703 "parser.tab.c"
    break;

  case 26: /* comando_simples: bloco_comandos  */
#line 197 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1709 "parser.tab.c"
    break;

  case 27: /* comando_simples: declaracao_variavel_local  */
#line 198 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1715 "parser.tab.c"
    break;

  case 28: /* comando_simples: comando_atribuicao  */
#line 199 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1721 "parser.tab.c"
    break;

  case 29: /* comando_simples: chamada_funcao  */
#line 200 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1727 "parser.tab.c"
    break;

  case 30: /* comando_simples: comando_retorno  */
#line 201 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1733 "parser.tab.c"
    break;

  case 31: /* comando_simples: comando_condicional  */
#line 202 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1739 "parser.tab.c"
    break;

  case 32: /* comando_simples: comando_enquanto  */
#line 203 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1745 "parser.tab.c"
    break;

  case 33: /* declaracao_variavel_global: TK_VAR TK_ID TK_ATRIB tipo  */
#line 207 "parser.y"
                             {
                                declare_variable_or_die((yyvsp[-2].valor_lexico).valor, (yyvsp[-2].valor_lexico).linha, (data_type_t)(yyvsp[0].dtype));
                                free((yyvsp[-2].valor_lexico).valor);
                                (yyval.node) = NULL;
                              }
#line 1755 "parser.tab.c"
    break;

  case 34: /* declaracao_variavel_local: TK_VAR TK_ID TK_ATRIB tipo inicializacao_opt  */
#line 216 "parser.y"
                              {
                                declare_variable_or_die((yyvsp[-3].valor_lexico).valor, (yyvsp[-3].valor_lexico).linha, (data_type_t)(yyvsp[-1].dtype));
                                if ((yyvsp[0].node)) {
                                  if ((yyvsp[0].node)->dtype != (int)(yyvsp[-1].dtype)) {
                                    fprintf(stderr, "Erro de tipo na inicialização da variável '%s' (linha %d).\n",
                                            (yyvsp[-3].valor_lexico).valor, (yyvsp[-3].valor_lexico).linha);
                                    free((yyvsp[-3].valor_lexico).valor);
                                    semantic_die(ERR_WRONG_TYPE);
                                  }
                                  asd_tree_t *no = asd_new("com");
                                  no->dtype = (int)(yyvsp[-1].dtype);
                                  asd_tree_t *id = asd_new((yyvsp[-3].valor_lexico).valor);
                                  id->dtype = (int)(yyvsp[-1].dtype);
                                  asd_add_child(no, id);
                                  asd_add_child(no, (yyvsp[0].node));
                                  symtab_entry_t *e = symtab_lookup(id->label);
                                  if (e && (yyvsp[0].node)->code) {
                                    no->code = iloc_list_new();
                                    iloc_list_concat(no->code, (yyvsp[0].node)->code); (yyvsp[0].node)->code = NULL;
                                    const char *base = e->is_global ? "rbss" : "rfp";
                                    iloc_list_append(no->code, iloc_make_storeAI((yyvsp[0].node)->place, base, e->offset));
                                  }
                                  (yyval.node) = no;
                                } else {
                                  (yyval.node) = NULL;
                                }
                                free((yyvsp[-3].valor_lexico).valor);
                              }
#line 1788 "parser.tab.c"
    break;

  case 35: /* inicializacao_opt: %empty  */
#line 247 "parser.y"
                              { (yyval.node) = NULL; }
#line 1794 "parser.tab.c"
    break;

  case 36: /* inicializacao_opt: TK_COM literal  */
#line 248 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1800 "parser.tab.c"
    break;

  case 37: /* literal: TK_LI_INTEIRO  */
#line 252 "parser.y"
                              { asd_tree_t *lit = asd_new((yyvsp[0].valor_lexico).valor); lit->dtype = TYPE_INT; ensure_place(lit); lit->code = iloc_list_new(); iloc_list_append(lit->code, iloc_make_loadI(atoi((yyvsp[0].valor_lexico).valor), lit->place)); (yyval.node) = lit; free((yyvsp[0].valor_lexico).valor); }
#line 1806 "parser.tab.c"
    break;

  case 38: /* literal: TK_LI_DECIMAL  */
#line 253 "parser.y"
                              { asd_tree_t *lit = asd_new((yyvsp[0].valor_lexico).valor); lit->dtype = TYPE_FLOAT; ensure_place(lit); lit->code = iloc_list_new(); iloc_list_append(lit->code, iloc_make_loadI((int)atof((yyvsp[0].valor_lexico).valor), lit->place)); (yyval.node) = lit; free((yyvsp[0].valor_lexico).valor); }
#line 1812 "parser.tab.c"
    break;

  case 39: /* comando_atribuicao: TK_ID TK_ATRIB expressao  */
#line 257 "parser.y"
                              {
                                (yyval.node) = build_assignment_node_or_die((yyvsp[-2].valor_lexico), (yyvsp[0].node));
                                if ((yyvsp[0].node) && (yyvsp[0].node)->code) {
                                  (yyval.node)->code = iloc_list_new();
                                  iloc_list_concat((yyval.node)->code, (yyvsp[0].node)->code); (yyvsp[0].node)->code = NULL;
                                  asd_tree_t *idnode = (yyval.node)->children[0];
                                  symtab_entry_t *e = symtab_lookup(idnode->label);
                                  if (e) {
                                    const char *base = e->is_global ? "rbss" : "rfp";
                                    iloc_list_append((yyval.node)->code, iloc_make_storeAI((yyvsp[0].node)->place, base, e->offset));
                                  }
                                }
                              }
#line 1830 "parser.tab.c"
    break;

  case 40: /* chamada_funcao: TK_ID '(' argumentos_opt ')'  */
#line 274 "parser.y"
                              {
                                (yyval.node) = build_call_node_or_die((yyvsp[-3].valor_lexico), (yyvsp[-1].ptr));
                              }
#line 1838 "parser.tab.c"
    break;

  case 41: /* argumentos_opt: %empty  */
#line 280 "parser.y"
                              { (yyval.ptr) = NULL; }
#line 1844 "parser.tab.c"
    break;

  case 42: /* argumentos_opt: lista_argumentos  */
#line 281 "parser.y"
                              { (yyval.ptr) = (yyvsp[0].ptr); }
#line 1850 "parser.tab.c"
    break;

  case 43: /* lista_argumentos: expressao  */
#line 285 "parser.y"
                              { (yyval.ptr) = arglist_new((yyvsp[0].node)); }
#line 1856 "parser.tab.c"
    break;

  case 44: /* lista_argumentos: expressao ',' lista_argumentos  */
#line 287 "parser.y"
                              {
                                (yyval.ptr) = arglist_prepend((yyvsp[-2].node), (arglist_t*)(yyvsp[0].ptr));
                              }
#line 1864 "parser.tab.c"
    break;

  case 45: /* comando_retorno: TK_RETORNA expressao TK_ATRIB tipo  */
#line 294 "parser.y"
                              {
                                if ((yyvsp[-2].node) && (data_type_t)(yyvsp[-2].node)->dtype != g_current_function_type) {
                                  fprintf(stderr, "Erro de tipo no retorno (linha %d).\n", yylineno);
                                  semantic_die(ERR_WRONG_TYPE);
                                }
                                if ((data_type_t)(yyvsp[0].dtype) != g_current_function_type) {
                                  fprintf(stderr, "Erro de tipo declarado no retorno (linha %d).\n", yylineno);
                                  semantic_die(ERR_WRONG_TYPE);
                                }
                                asd_tree_t *ret = asd_new("retorna");
                                ret->dtype = (yyvsp[-2].node) ? (yyvsp[-2].node)->dtype : (int)g_current_function_type;
                                if ((yyvsp[-2].node)) asd_add_child(ret, (yyvsp[-2].node));
                                (yyval.node) = ret;
                              }
#line 1883 "parser.tab.c"
    break;

  case 46: /* comando_condicional: TK_SE '(' expressao ')' bloco_comandos senao_opt  */
#line 312 "parser.y"
                              {
                                ensure_same_dtype_or_die_if_blocks((yyvsp[-1].node), (yyvsp[0].node));
                                asd_tree_t *n = asd_new("se");
                                n->dtype = (yyvsp[-3].node) ? (yyvsp[-3].node)->dtype : TYPE_UNDEFINED;
                                if ((yyvsp[-3].node)) asd_add_child(n, (yyvsp[-3].node));
                                if ((yyvsp[-1].node)) asd_add_child(n, (yyvsp[-1].node));
                                if ((yyvsp[0].node)) asd_add_child(n, (yyvsp[0].node));
                                /* Geração de código ILOC para if/else */
                                if ((yyvsp[-3].node)) ensure_place((yyvsp[-3].node));
                                const char *Ltrue = iloc_new_label();
                                const char *Lfalse = iloc_new_label();
                                const char *Lend = iloc_new_label();
                                n->code = iloc_list_new();
                                if ((yyvsp[-3].node) && (yyvsp[-3].node)->code) { iloc_list_concat(n->code, (yyvsp[-3].node)->code); (yyvsp[-3].node)->code = NULL; }
                                if ((yyvsp[-3].node)) {
                                  /* cbr cond -> Ltrue, (Lfalse ou Lend se não houver else) */
                                  if ((yyvsp[0].node)) iloc_list_append(n->code, iloc_make_cbr((yyvsp[-3].node)->place, Ltrue, Lfalse));
                                  else iloc_list_append(n->code, iloc_make_cbr((yyvsp[-3].node)->place, Ltrue, Lend));
                                }
                                /* Bloco 'entao' */
                                iloc_list_append(n->code, iloc_make_nop(Ltrue));
                                if ((yyvsp[-1].node) && (yyvsp[-1].node)->code) { iloc_list_concat(n->code, (yyvsp[-1].node)->code); (yyvsp[-1].node)->code = NULL; }
                                if ((yyvsp[0].node)) {
                                  /* salta para fim após executar 'entao' */
                                  iloc_list_append(n->code, iloc_make_jumpI(Lend));
                                  /* bloco 'senao' */
                                  iloc_list_append(n->code, iloc_make_nop(Lfalse));
                                  if ((yyvsp[0].node)->code) { iloc_list_concat(n->code, (yyvsp[0].node)->code); (yyvsp[0].node)->code = NULL; }
                                }
                                /* label de fim */
                                iloc_list_append(n->code, iloc_make_nop(Lend));
                                (yyval.node) = n;
                              }
#line 1921 "parser.tab.c"
    break;

  case 47: /* senao_opt: %empty  */
#line 348 "parser.y"
                              { (yyval.node) = NULL; }
#line 1927 "parser.tab.c"
    break;

  case 48: /* senao_opt: TK_SENAO bloco_comandos  */
#line 349 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1933 "parser.tab.c"
    break;

  case 49: /* comando_enquanto: TK_ENQUANTO '(' expressao ')' bloco_comandos  */
#line 354 "parser.y"
                              {
                                asd_tree_t *n = asd_new("enquanto");
                                n->dtype = (yyvsp[-2].node) ? (yyvsp[-2].node)->dtype : TYPE_UNDEFINED;
                                if ((yyvsp[-2].node)) asd_add_child(n, (yyvsp[-2].node));
                                if ((yyvsp[0].node)) asd_add_child(n, (yyvsp[0].node));
                                /* Geração de código ILOC para while */
                                if ((yyvsp[-2].node)) ensure_place((yyvsp[-2].node));
                                const char *Lcond = iloc_new_label();
                                const char *Lbody = iloc_new_label();
                                const char *Lend = iloc_new_label();
                                n->code = iloc_list_new();
                                /* jumpI para avaliação da condição */
                                iloc_list_append(n->code, iloc_make_jumpI(Lcond));
                                /* label condição */
                                iloc_list_append(n->code, iloc_make_nop(Lcond));
                                if ((yyvsp[-2].node) && (yyvsp[-2].node)->code) { iloc_list_concat(n->code, (yyvsp[-2].node)->code); (yyvsp[-2].node)->code = NULL; }
                                if ((yyvsp[-2].node)) iloc_list_append(n->code, iloc_make_cbr((yyvsp[-2].node)->place, Lbody, Lend));
                                /* corpo */
                                iloc_list_append(n->code, iloc_make_nop(Lbody));
                                if ((yyvsp[0].node) && (yyvsp[0].node)->code) { iloc_list_concat(n->code, (yyvsp[0].node)->code); (yyvsp[0].node)->code = NULL; }
                                /* volta para condição */
                                iloc_list_append(n->code, iloc_make_jumpI(Lcond));
                                /* fim */
                                iloc_list_append(n->code, iloc_make_nop(Lend));
                                (yyval.node) = n;
                              }
#line 1964 "parser.tab.c"
    break;

  case 50: /* expressao: expressao_or  */
#line 383 "parser.y"
                            { (yyval.node) = (yyvsp[0].node); }
#line 1970 "parser.tab.c"
    break;

  case 51: /* expressao_or: expressao_and  */
#line 387 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1976 "parser.tab.c"
    break;

  case 52: /* expressao_or: expressao_or '|' expressao_and  */
#line 389 "parser.y"
                              { (yyval.node) = mk_binop_equal("|", "|", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 1982 "parser.tab.c"
    break;

  case 53: /* expressao_and: expressao_eq  */
#line 393 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 1988 "parser.tab.c"
    break;

  case 54: /* expressao_and: expressao_and '&' expressao_eq  */
#line 395 "parser.y"
                              { (yyval.node) = mk_binop_equal("&", "&", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 1994 "parser.tab.c"
    break;

  case 55: /* expressao_eq: expressao_rel  */
#line 399 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2000 "parser.tab.c"
    break;

  case 56: /* expressao_eq: expressao_eq TK_OC_EQ expressao_rel  */
#line 401 "parser.y"
                              { (yyval.node) = mk_binop_equal("==", "==", (yyvsp[-2].node), (yyvsp[0].node), TYPE_INT); }
#line 2006 "parser.tab.c"
    break;

  case 57: /* expressao_eq: expressao_eq TK_OC_NE expressao_rel  */
#line 403 "parser.y"
                              { (yyval.node) = mk_binop_equal("!=", "!=", (yyvsp[-2].node), (yyvsp[0].node), TYPE_INT); }
#line 2012 "parser.tab.c"
    break;

  case 58: /* expressao_rel: expressao_add  */
#line 407 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2018 "parser.tab.c"
    break;

  case 59: /* expressao_rel: expressao_rel '<' expressao_add  */
#line 409 "parser.y"
                              { (yyval.node) = mk_binop_equal("<", "<", (yyvsp[-2].node), (yyvsp[0].node), TYPE_INT); }
#line 2024 "parser.tab.c"
    break;

  case 60: /* expressao_rel: expressao_rel '>' expressao_add  */
#line 411 "parser.y"
                              { (yyval.node) = mk_binop_equal(">", ">", (yyvsp[-2].node), (yyvsp[0].node), TYPE_INT); }
#line 2030 "parser.tab.c"
    break;

  case 61: /* expressao_rel: expressao_rel TK_OC_LE expressao_add  */
#line 413 "parser.y"
                              { (yyval.node) = mk_binop_equal("<=", "<=", (yyvsp[-2].node), (yyvsp[0].node), TYPE_INT); }
#line 2036 "parser.tab.c"
    break;

  case 62: /* expressao_rel: expressao_rel TK_OC_GE expressao_add  */
#line 415 "parser.y"
                              { (yyval.node) = mk_binop_equal(">=", ">=", (yyvsp[-2].node), (yyvsp[0].node), TYPE_INT); }
#line 2042 "parser.tab.c"
    break;

  case 63: /* expressao_add: expressao_mul  */
#line 419 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2048 "parser.tab.c"
    break;

  case 64: /* expressao_add: expressao_add '+' expressao_mul  */
#line 421 "parser.y"
                              { (yyval.node) = mk_binop_equal("+", "+", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 2054 "parser.tab.c"
    break;

  case 65: /* expressao_add: expressao_add '-' expressao_mul  */
#line 423 "parser.y"
                              { (yyval.node) = mk_binop_equal("-", "-", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 2060 "parser.tab.c"
    break;

  case 66: /* expressao_mul: expressao_unaria  */
#line 427 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2066 "parser.tab.c"
    break;

  case 67: /* expressao_mul: expressao_mul '*' expressao_unaria  */
#line 429 "parser.y"
                              { (yyval.node) = mk_binop_equal("*", "*", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 2072 "parser.tab.c"
    break;

  case 68: /* expressao_mul: expressao_mul '/' expressao_unaria  */
#line 431 "parser.y"
                              { (yyval.node) = mk_binop_equal("/", "/", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 2078 "parser.tab.c"
    break;

  case 69: /* expressao_mul: expressao_mul '%' expressao_unaria  */
#line 433 "parser.y"
                              { (yyval.node) = mk_binop_equal("%", "%", (yyvsp[-2].node), (yyvsp[0].node), RESULT_SAME_AS_LEFT); }
#line 2084 "parser.tab.c"
    break;

  case 70: /* expressao_unaria: expressao_primaria  */
#line 437 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2090 "parser.tab.c"
    break;

  case 71: /* expressao_unaria: '!' expressao_unaria  */
#line 438 "parser.y"
                              { (yyval.node) = mk_unary("!", (yyvsp[0].node)); }
#line 2096 "parser.tab.c"
    break;

  case 72: /* expressao_unaria: '+' expressao_unaria  */
#line 439 "parser.y"
                              { (yyval.node) = mk_unary("+", (yyvsp[0].node)); }
#line 2102 "parser.tab.c"
    break;

  case 73: /* expressao_unaria: '-' expressao_unaria  */
#line 440 "parser.y"
                              { (yyval.node) = mk_unary("-", (yyvsp[0].node)); }
#line 2108 "parser.tab.c"
    break;

  case 74: /* expressao_primaria: chamada_funcao  */
#line 444 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2114 "parser.tab.c"
    break;

  case 75: /* expressao_primaria: literal  */
#line 445 "parser.y"
                              { (yyval.node) = (yyvsp[0].node); }
#line 2120 "parser.tab.c"
    break;

  case 76: /* expressao_primaria: TK_ID  */
#line 446 "parser.y"
                              {
                                (yyval.node) = make_id_var_node_or_die_expr((yyvsp[0].valor_lexico));
                                symtab_entry_t *e = symtab_lookup((yyvsp[0].valor_lexico).valor);
                                if (e && e->nature == NATURE_VARIABLE) {
                                  ensure_place((yyval.node));
                                  (yyval.node)->code = iloc_list_new();
                                  const char *base = e->is_global ? "rbss" : "rfp";
                                  iloc_list_append((yyval.node)->code, iloc_make_loadAI(base, e->offset, (yyval.node)->place));
                                }
                              }
#line 2135 "parser.tab.c"
    break;

  case 77: /* expressao_primaria: '(' expressao ')'  */
#line 456 "parser.y"
                              { (yyval.node) = (yyvsp[-1].node); }
#line 2141 "parser.tab.c"
    break;


#line 2145 "parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 459 "parser.y"


#include <stdio.h>
extern int yylineno;
void yyerror (char const *mensagem) {
  fprintf(stderr, "Erro sintático na linha %d: %s\n", yylineno, mensagem);
}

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
  if (lhs && rhs) {
    ensure_place(lhs); ensure_place(rhs); ensure_place(n);
    iloc_list_t *c = node_code(n);
    code_concat_node(c, lhs);
    code_concat_node(c, rhs);
    if (strcmp(node_label, "+")==0) iloc_list_append(c, iloc_make_binary_rr("add", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "-")==0) iloc_list_append(c, iloc_make_binary_rr("sub", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "*")==0) iloc_list_append(c, iloc_make_binary_rr("mult", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "/")==0) iloc_list_append(c, iloc_make_binary_rr("div", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "|")==0) iloc_list_append(c, iloc_make_binary_rr("or", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "&")==0) iloc_list_append(c, iloc_make_binary_rr("and", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "==")==0) iloc_list_append(c, iloc_make_cmp("cmp_EQ", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "!=")==0) iloc_list_append(c, iloc_make_cmp("cmp_NE", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "<")==0) iloc_list_append(c, iloc_make_cmp("cmp_LT", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, ">=")==0) iloc_list_append(c, iloc_make_cmp("cmp_GE", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, ">")==0) iloc_list_append(c, iloc_make_cmp("cmp_GT", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "<=")==0) iloc_list_append(c, iloc_make_cmp("cmp_LE", lhs->place, rhs->place, n->place));
    else if (strcmp(node_label, "%")==0) iloc_list_append(c, iloc_make_binary_rr("sub", lhs->place, rhs->place, n->place)); /* simplificação */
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
  symtab_entry_t *e = symtab_insert(name, line, NATURE_VARIABLE, type);
  if (e) {
    symtab_alloc_var_and_get_offset(e, 4); /* tamanho fixo para int */
  }
}

static asd_tree_t *build_assignment_node_or_die(valor_lexico_t idtok, asd_tree_t *expr) {
  symtab_entry_t *e = symtab_lookup(idtok.valor);
  if (!e) {
    fprintf(stderr, "Erro: identificador '%s' não declarado (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    semantic_die(ERR_UNDECLARED);
  }
  if (e->nature == NATURE_FUNCTION) {
    fprintf(stderr, "Erro: '%s' é função (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    semantic_die(ERR_FUNCTION);
  }
  if (expr && e->type != (data_type_t)expr->dtype) {
    fprintf(stderr, "Erro de tipo em atribuição para '%s' (linha %d).\n", idtok.valor, idtok.linha);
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
    return tail;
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
    fprintf(stderr, "Erro: faltam argumentos na chamada de '%s' (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    arglist_free(alist);
    semantic_die(ERR_MISSING_ARGS);
  }
  if ((size_t)argc > e->n_params) {
    fprintf(stderr, "Erro: argumentos em excesso na chamada de '%s' (linha %d).\n", idtok.valor, idtok.linha);
    free(idtok.valor);
    arglist_free(alist);
    semantic_die(ERR_EXCESS_ARGS);
  }
  for (int i = 0; i < argc; ++i) {
    if (alist->types[i] != (int)e->param_types[i]) {
      fprintf(stderr, "Erro: tipo incorreto no argumento %d da chamada de '%s' (linha %d).\n", i+1, idtok.valor, idtok.linha);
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
    fprintf(stderr, "Erro de tipo em blocos do if (linha %d).\n", yylineno);
    semantic_die(ERR_WRONG_TYPE);
  }
}

static void function_begin(valor_lexico_t idtok, data_type_t ret_type, void *params_ptr) {
  symtab_entry_t *exist = symtab_lookup_local(idtok.valor);
  if (exist) {
    fprintf(stderr, "Erro: identificador '%s' na linha %d já declarado.\n", idtok.valor, idtok.linha);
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
  symtab_push(); /* escopo local da função */
  param_list_free(plist);
  free(idtok.valor);
}

static asd_tree_t *function_end(asd_tree_t *body) {
  asd_tree_t *func = asd_new(g_current_function_name ? g_current_function_name : "<func>");
  if (body) asd_add_child(func, body);
  if (body && body->code) {
    func->code = body->code; body->code = NULL; /* transfere código do corpo para a função */
  }
  symtab_pop();
  if (g_current_function_name) { free(g_current_function_name); g_current_function_name = NULL; }
  g_current_function_type = TYPE_UNDEFINED;
  return func;
}

static void semantic_die(int code) {
  asd_free_all_allocated();
  symtab_free_all();
  yylex_destroy();
  exit(code);
}
