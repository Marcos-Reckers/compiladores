#ifndef _ASD_H_
#define _ASD_H_

typedef struct asd_tree {
  char *label;
  int dtype;
  int number_of_children;
  struct asd_tree **children;
} asd_tree_t;

asd_tree_t *asd_new(const char *label);

void asd_free(asd_tree_t *tree);

void asd_add_child(asd_tree_t *tree, asd_tree_t *child);

void asd_print(asd_tree_t *tree);

void asd_print_graphviz (asd_tree_t *tree);

void asd_free_all_allocated(void);

void asd_alloc_registry_clear(void);

#endif