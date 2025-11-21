#ifndef _ASD_H_
#define _ASD_H_

/* Forward declaration para lista de instruções ILOC (definida na etapa 5) */
struct iloc_list;

typedef struct asd_tree
{
  /* Campos já existentes (etapa 4) */
  char *label;
  int dtype;
  int number_of_children;
  struct asd_tree **children;

  /* Etapa 5: campos extras para geração de código ILOC */
  /* place: registrador temporário com o valor resultante deste nó (ex: "r1"). */
  char *place;
  /* code: ponteiro para a lista de operações ILOC geradas para este nó. */
  struct iloc_list *code;
} asd_tree_t;

asd_tree_t *asd_new(const char *label);

void asd_free(asd_tree_t *tree);

void asd_add_child(asd_tree_t *tree, asd_tree_t *child);

void asd_print(asd_tree_t *tree);

void asd_print_graphviz(asd_tree_t *tree);

void asd_free_all_allocated(void);

void asd_alloc_registry_clear(void);

#endif
