#include "iloc.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int g_temp_counter = 1;  /* r1, r2, ... */
static int g_label_counter = 1; /* L1, L2, ... */

static char *strdup_safe(const char *s)
{
  if (!s)
    return NULL;
  char *d = malloc(strlen(s) + 1);
  if (d)
    strcpy(d, s);
  return d;
}

iloc_op_t *iloc_op_new(const char *label, const char *opcode,
                       int n_srcs, const char **srcs,
                       int n_dests, const char **dests)
{
  iloc_op_t *op = (iloc_op_t *)calloc(1, sizeof(iloc_op_t));
  if (!op)
    return NULL;
  op->label = strdup_safe(label);
  op->opcode = strdup_safe(opcode);
  op->n_srcs = n_srcs;
  op->n_dests = n_dests;
  if (n_srcs > 0)
  {
    op->srcs = (char **)calloc(n_srcs, sizeof(char *));
    for (int i = 0; i < n_srcs; i++)
      op->srcs[i] = strdup_safe(srcs[i]);
  }
  if (n_dests > 0)
  {
    op->dests = (char **)calloc(n_dests, sizeof(char *));
    for (int i = 0; i < n_dests; i++)
      op->dests[i] = strdup_safe(dests[i]);
  }
  return op;
}

void iloc_op_free(iloc_op_t *op)
{
  if (!op)
    return;
  free(op->label);
  free(op->opcode);
  for (int i = 0; i < op->n_srcs; i++)
    free(op->srcs[i]);
  for (int i = 0; i < op->n_dests; i++)
    free(op->dests[i]);
  free(op->srcs);
  free(op->dests);
  free(op);
}

iloc_list_t *iloc_list_new(void)
{
  return (iloc_list_t *)calloc(1, sizeof(iloc_list_t));
}

void iloc_list_append(iloc_list_t *list, iloc_op_t *op)
{
  if (!list || !op)
    return;
  iloc_node_t *n = (iloc_node_t *)calloc(1, sizeof(iloc_node_t));
  if (!n)
    return;
  n->op = op;
  if (!list->head)
    list->head = n;
  else
    list->tail->next = n;
  list->tail = n;
  list->length++;
}

void iloc_list_concat(iloc_list_t *dst, iloc_list_t *src)
{
  if (!dst || !src || !src->head)
  {
    return;
  }
  if (!dst->head)
  {
    dst->head = src->head;
    dst->tail = src->tail;
    dst->length = src->length;
  }
  else
  {
    dst->tail->next = src->head;
    dst->tail = src->tail;
    dst->length += src->length;
  }
  /* src fica "vazio" logicamente */
  src->head = src->tail = NULL;
  src->length = 0;
  free(src);
}

void iloc_list_free(iloc_list_t *list)
{
  if (!list)
    return;
  iloc_node_t *it = list->head;
  while (it)
  {
    iloc_node_t *nx = it->next;
    iloc_op_free(it->op);
    free(it);
    it = nx;
  }
  free(list);
}

static int is_control_arrow(const char *opcode)
{
  if (!opcode)
    return 0;
  return (!strncmp(opcode, "cmp_", 4) || !strcmp(opcode, "cbr") || !strcmp(opcode, "jumpI") || !strcmp(opcode, "jump"));
}

void iloc_list_print(const iloc_list_t *list, FILE *out)
{
  if (!list)
    return;
  for (iloc_node_t *it = list->head; it; it = it->next)
  {
    iloc_op_t *op = it->op;
    if (!op)
      continue;
    if (op->label)
      fprintf(out, "%s:", op->label);
    /* opcode */
    fprintf(out, "%s", op->opcode);
    /* fontes */
    if (op->n_srcs > 0)
    {
      fprintf(out, " ");
      for (int i = 0; i < op->n_srcs; i++)
      {
        fprintf(out, "%s", op->srcs[i]);
        if (i < op->n_srcs - 1)
          fprintf(out, ", ");
      }
    }
    /* seta */
    if (op->n_dests > 0)
    {
      fprintf(out, " %s ", is_control_arrow(op->opcode) ? "->" : "=>");
      for (int i = 0; i < op->n_dests; i++)
      {
        fprintf(out, "%s", op->dests[i]);
        if (i < op->n_dests - 1)
          fprintf(out, ", ");
      }
    }
    fprintf(out, "\n");
  }
}

char *iloc_new_temp(void)
{
  char buf[32];
  snprintf(buf, sizeof(buf), "r%d", g_temp_counter++);
  return strdup_safe(buf);
}

char *iloc_new_label(void)
{
  char buf[32];
  snprintf(buf, sizeof(buf), "L%d", g_label_counter++);
  return strdup_safe(buf);
}

/* Helpers */
iloc_op_t *iloc_make_loadI(int cte, const char *rdest)
{
  char cbuf[32];
  snprintf(cbuf, sizeof(cbuf), "%d", cte);
  const char *srcs[1] = {cbuf};
  const char *dests[1] = {rdest};
  return iloc_op_new(NULL, "loadI", 1, srcs, 1, dests);
}

iloc_op_t *iloc_make_loadAI(const char *rbase, int offset, const char *rdest)
{
  char obuf[32];
  snprintf(obuf, sizeof(obuf), "%d", offset);
  const char *srcs[2] = {rbase, obuf};
  const char *dests[1] = {rdest};
  return iloc_op_new(NULL, "loadAI", 2, srcs, 1, dests);
}

iloc_op_t *iloc_make_storeAI(const char *rsrc, const char *rbase, int offset)
{
  char obuf[32];
  snprintf(obuf, sizeof(obuf), "%d", offset);
  const char *srcs[1] = {rsrc};
  const char *dests[2] = {rbase, obuf};
  return iloc_op_new(NULL, "storeAI", 1, srcs, 2, dests);
}

iloc_op_t *iloc_make_binary_rr(const char *opcode, const char *r1, const char *r2, const char *rdest)
{
  const char *srcs[2] = {r1, r2};
  const char *dests[1] = {rdest};
  return iloc_op_new(NULL, opcode, 2, srcs, 1, dests);
}

iloc_op_t *iloc_make_binary_ri(const char *opcode, const char *r1, int imm, const char *rdest)
{
  char ibuf[32];
  snprintf(ibuf, sizeof(ibuf), "%d", imm);
  const char *srcs[2] = {r1, ibuf};
  const char *dests[1] = {rdest};
  return iloc_op_new(NULL, opcode, 2, srcs, 1, dests);
}

iloc_op_t *iloc_make_cmp(const char *cmp_opcode, const char *r1, const char *r2, const char *rdest)
{
  const char *srcs[2] = {r1, r2};
  const char *dests[1] = {rdest};
  return iloc_op_new(NULL, cmp_opcode, 2, srcs, 1, dests);
}

iloc_op_t *iloc_make_cbr(const char *rcond, const char *ltrue, const char *lfalse)
{
  const char *srcs[1] = {rcond};
  const char *dests[2] = {ltrue, lfalse};
  return iloc_op_new(NULL, "cbr", 1, srcs, 2, dests);
}

iloc_op_t *iloc_make_jumpI(const char *label)
{
  const char *dests[1] = {label};
  return iloc_op_new(NULL, "jumpI", 0, NULL, 1, dests);
}

iloc_op_t *iloc_make_nop(const char *label)
{
  return iloc_op_new(label, "nop", 0, NULL, 0, NULL);
}

iloc_op_t *iloc_make_halt(void)
{
  return iloc_op_new(NULL, "halt", 0, NULL, 0, NULL);
}
