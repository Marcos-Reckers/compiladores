#include "symtab.h"
#include <stdlib.h>
#include <string.h>

typedef struct sym_node_s {
  symtab_entry_t entry;
  struct sym_node_s *next;
} sym_node_t;

typedef struct scope_s {
  sym_node_t *symbols;    
  struct scope_s *next;   
} scope_t;

static scope_t *g_scope_stack = NULL; 

static sym_node_t *sym_create_node(const char *name, int line, symbol_nature_t nature, data_type_t type) {
  sym_node_t *n = (sym_node_t *)calloc(1, sizeof(sym_node_t));
  if (!n) return NULL;
  n->entry.name = strdup(name);
  n->entry.line = line;
  n->entry.nature = nature;
  n->entry.type = type;
  n->entry.n_params = 0;
  n->entry.param_types = NULL;
  n->next = NULL;
  return n;
}

param_type_t *param_list_single(data_type_t t) {
  param_type_t *p = (param_type_t *)calloc(1, sizeof(param_type_t));
  if (!p) return NULL;
  p->type = t;
  p->next = NULL;
  return p;
}

param_type_t *param_list_append(param_type_t *list, data_type_t t) {
  param_type_t *node = param_list_single(t);
  if (!node) return list;
  if (!list) return node;
  param_type_t *it = list;
  while (it->next) it = it->next;
  it->next = node;
  return list;
}

size_t param_list_count(const param_type_t *list) {
  size_t n = 0;
  while (list) { n++; list = list->next; }
  return n;
}

data_type_t *param_list_to_array(const param_type_t *list) {
  size_t n = param_list_count(list);
  if (n == 0) return NULL;
  data_type_t *arr = (data_type_t *)calloc(n, sizeof(data_type_t));
  if (!arr) return NULL;
  for (size_t i = 0; i < n; ++i) {
    arr[i] = list->type;
    list = list->next;
  }
  return arr;
}

void param_list_free(param_type_t *list) {
  while (list) {
    param_type_t *n = list->next;
    free(list);
    list = n;
  }
}

void symtab_init(void) {
  if (g_scope_stack) return; 
  g_scope_stack = (scope_t *)calloc(1, sizeof(scope_t));
}

void symtab_free_all(void) {
  while (g_scope_stack) {
    sym_node_t *sn = g_scope_stack->symbols;
    while (sn) {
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

void symtab_push(void) {
  scope_t *sc = (scope_t *)calloc(1, sizeof(scope_t));
  sc->next = g_scope_stack;
  g_scope_stack = sc;
}

void symtab_pop(void) {
  if (!g_scope_stack) return;
  sym_node_t *sn = g_scope_stack->symbols;
  while (sn) {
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

symtab_entry_t *symtab_insert(const char *name, int line, symbol_nature_t nature, data_type_t type) {
  if (!g_scope_stack) symtab_init();
  for (sym_node_t *it = g_scope_stack->symbols; it; it = it->next) {
    if (strcmp(it->entry.name, name) == 0) {
      return NULL; 
    }
  }
  sym_node_t *node = sym_create_node(name, line, nature, type);
  node->next = g_scope_stack->symbols;
  g_scope_stack->symbols = node;
  return &node->entry;
}

symtab_entry_t *symtab_lookup_local(const char *name) {
  if (!g_scope_stack) return NULL;
  for (sym_node_t *it = g_scope_stack->symbols; it; it = it->next) {
    if (strcmp(it->entry.name, name) == 0) return &it->entry;
  }
  return NULL;
}

symtab_entry_t *symtab_lookup(const char *name) {
  for (scope_t *sc = g_scope_stack; sc; sc = sc->next) {
    for (sym_node_t *it = sc->symbols; it; it = it->next) {
      if (strcmp(it->entry.name, name) == 0) return &it->entry;
    }
  }
  return NULL;
}

const char *type_to_string(data_type_t t) {
  switch (t) {
    case TYPE_INT: return "inteiro";
    case TYPE_FLOAT: return "decimal";
    default: return "<indefinido>";
  }
}