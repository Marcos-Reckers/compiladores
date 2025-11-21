#include <stdio.h>
#include "asd.h"
#include "iloc.h"
extern int yyparse(void);
extern int yylex_destroy(void);
asd_tree_t *arvore = NULL;
int main(int argc, char **argv)
{
  int ret = yyparse();
  if (ret == 0)
  {
    /* Se a raiz tiver código gerado, imprime na stdout */
    if (arvore && arvore->code)
    {
      iloc_list_print(arvore->code, stdout);
    }
    /* Por convenção, garantir halt ao final */
    fputs("halt\n", stdout);
  }

  asd_free(arvore);
  asd_alloc_registry_clear();
  yylex_destroy();
  return ret;
}
