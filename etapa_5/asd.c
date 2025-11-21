#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "asd.h"
#include "iloc.h" /* para liberar listas de código quando existirem */

/* Lista para rastrear todas as alocações para liberação em semantic_die */
typedef struct _asd_node_list
{
  asd_tree_t *node;
  struct _asd_node_list *next;
} _asd_node_list_t;

static _asd_node_list_t *_asd_alloc_list = NULL;

asd_tree_t *asd_new(const char *label)
{
  asd_tree_t *ret = calloc(1, sizeof(asd_tree_t));
  if (ret)
  {
    ret->label = strdup(label ? label : "<null>");
    ret->dtype = 0; /* indefinido */
    ret->number_of_children = 0;
    ret->children = NULL;
    ret->place = NULL; /* será preenchido durante geração de código */
    ret->code = NULL;  /* lista de instruções ILOC resultante */
    _asd_node_list_t *n = calloc(1, sizeof(_asd_node_list_t));
    if (n)
    {
      n->node = ret;
      n->next = _asd_alloc_list;
      _asd_alloc_list = n;
    }
  }
  return ret;
}

void asd_free(asd_tree_t *tree)
{
  if (!tree)
  {
    return;
  }
  for (int i = 0; i < tree->number_of_children; i++)
  {
    asd_free(tree->children[i]);
  }
  free(tree->children);
  free(tree->label);
  free(tree->place);
  if (tree->code)
  {
    iloc_list_free(tree->code);
    tree->code = NULL;
  }
  free(tree);
}

void asd_add_child(asd_tree_t *tree, asd_tree_t *child)
{
  if (!tree || !child)
  {
    printf("Erro: %s recebeu parâmetro tree = %p / %p.\n", __FUNCTION__, tree, child);
    return;
  }
  tree->number_of_children++;
  tree->children = realloc(tree->children, tree->number_of_children * sizeof(asd_tree_t *));
  tree->children[tree->number_of_children - 1] = child;
}

static void _asd_print(FILE *foutput, asd_tree_t *tree, int profundidade)
{
  if (!tree)
  {
    printf("Erro: %s recebeu parâmetro tree = %p.\n", __FUNCTION__, tree);
    return;
  }
  fprintf(foutput, "%d%*s: Nó '%s' (place=%s) tem %d filhos:\n", profundidade, profundidade * 2, "", tree->label, tree->place ? tree->place : "-", tree->number_of_children);
  for (int i = 0; i < tree->number_of_children; i++)
  {
    _asd_print(foutput, tree->children[i], profundidade + 1);
  }
}

void asd_print(asd_tree_t *tree)
{
  FILE *foutput = stderr;
  if (tree)
    _asd_print(foutput, tree, 0);
  else
    printf("Erro: %s recebeu parâmetro tree = %p.\n", __FUNCTION__, tree);
}

static void _asd_print_graphviz(FILE *foutput, asd_tree_t *tree)
{
  if (!tree)
  {
    printf("Erro: %s recebeu parâmetro tree = %p.\n", __FUNCTION__, tree);
    return;
  }
  fprintf(foutput, "  %ld [ label=\"%s\\n(place=%s)\" ];\n", (long)tree, tree->label, tree->place ? tree->place : "-");
  for (int i = 0; i < tree->number_of_children; i++)
  {
    fprintf(foutput, "  %ld -> %ld;\n", (long)tree, (long)tree->children[i]);
    _asd_print_graphviz(foutput, tree->children[i]);
  }
}

void asd_print_graphviz(asd_tree_t *tree)
{
  FILE *foutput = stdout;
  if (tree)
  {
    fprintf(foutput, "digraph grafo {\n");
    _asd_print_graphviz(foutput, tree);
    fprintf(foutput, "}\n");
  }
  else
  {
    printf("Erro: %s recebeu parâmetro tree = %p.\n", __FUNCTION__, tree);
  }
}

void asd_free_all_allocated(void)
{
  _asd_node_list_t *it = _asd_alloc_list;
  while (it)
  {
    asd_tree_t *t = it->node;
    if (t)
    {
      free(t->children);
      free(t->label);
      free(t->place);
      if (t->code)
      {
        iloc_list_free(t->code);
        t->code = NULL;
      }
      free(t);
    }
    _asd_node_list_t *nx = it->next;
    free(it);
    it = nx;
  }
  _asd_alloc_list = NULL;
}

void asd_alloc_registry_clear(void)
{
  _asd_node_list_t *it = _asd_alloc_list;
  while (it)
  {
    _asd_node_list_t *nx = it->next;
    free(it);
    it = nx;
  }
  _asd_alloc_list = NULL;
}
