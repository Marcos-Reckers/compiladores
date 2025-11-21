#ifndef SYMTAB_H
#define SYMTAB_H

#include <stddef.h>

typedef enum
{
  NATURE_LITERAL = 0,
  NATURE_VARIABLE = 1,
  NATURE_FUNCTION = 2
} symbol_nature_t;

typedef enum
{
  TYPE_UNDEFINED = 0,
  TYPE_INT = 1,
  TYPE_FLOAT = 2
} data_type_t;

typedef struct param_type_s
{
  data_type_t type;
  struct param_type_s *next;
} param_type_t;

typedef struct symtab_entry_s
{
  char *name;
  int line;
  symbol_nature_t nature;
  data_type_t type;
  size_t n_params;
  data_type_t *param_types;
  /* Etapa 5: endereçamento */
  int is_global; /* 1 se global, 0 se local */
  int offset;    /* deslocamento relativo a rbss (globais) ou rfp (locais) */
} symtab_entry_t;

param_type_t *param_list_single(data_type_t t);
param_type_t *param_list_append(param_type_t *list, data_type_t t);
size_t param_list_count(const param_type_t *list);
data_type_t *param_list_to_array(const param_type_t *list);
void param_list_free(param_type_t *list);

void symtab_init(void);
void symtab_free_all(void);
void symtab_push(void);
void symtab_pop(void);

symtab_entry_t *symtab_insert(const char *name, int line, symbol_nature_t nature, data_type_t type);

symtab_entry_t *symtab_lookup_local(const char *name);

symtab_entry_t *symtab_lookup(const char *name);

const char *type_to_string(data_type_t t);

/* Etapa 5: controle dos offsets por escopo */
void symtab_mark_global_scope(void); /* marca escopo atual como global para novos símbolos */
int symtab_is_current_scope_global(void);
int symtab_alloc_var_and_get_offset(symtab_entry_t *e, int size);
int symtab_current_locals_size(void);  /* total alocado (negativo para baixo da pilha) */
int symtab_current_globals_size(void); /* total alocado no segmento de dados */

#endif
