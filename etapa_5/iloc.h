#ifndef ILOC_H
#define ILOC_H

#include <stdio.h>

/* Representa uma operação ILOC */
typedef struct iloc_op_s
{
  char *label;  /* rótulo opcional (sem ':') */
  char *opcode; /* nome da operação, ex: add, loadI, cbr */
  char **srcs;  /* operandos fontes na ordem */
  int n_srcs;
  char **dests; /* operandos destino na ordem */
  int n_dests;
} iloc_op_t;

typedef struct iloc_node_s
{
  iloc_op_t *op;
  struct iloc_node_s *next;
} iloc_node_t;

typedef struct iloc_list
{
  iloc_node_t *head;
  iloc_node_t *tail;
  int length;
} iloc_list_t;

/* Criação básica */
iloc_op_t *iloc_op_new(const char *label, const char *opcode,
                       int n_srcs, const char **srcs,
                       int n_dests, const char **dests);
void iloc_op_free(iloc_op_t *op);

iloc_list_t *iloc_list_new(void);
void iloc_list_append(iloc_list_t *list, iloc_op_t *op);
void iloc_list_concat(iloc_list_t *dst, iloc_list_t *src);
void iloc_list_free(iloc_list_t *list);

/* Impressão */
void iloc_list_print(const iloc_list_t *list, FILE *out);

/* Geradores de nomes */
char *iloc_new_temp(void);  /* r<numero> */
char *iloc_new_label(void); /* L<numero> */

/* Helpers de criação de operações comuns (subset usado na etapa 5) */
iloc_op_t *iloc_make_loadI(int cte, const char *rdest);
iloc_op_t *iloc_make_loadAI(const char *rbase, int offset, const char *rdest);
iloc_op_t *iloc_make_storeAI(const char *rsrc, const char *rbase, int offset);
iloc_op_t *iloc_make_binary_rr(const char *opcode, const char *r1, const char *r2, const char *rdest);
iloc_op_t *iloc_make_binary_ri(const char *opcode, const char *r1, int imm, const char *rdest);
iloc_op_t *iloc_make_cmp(const char *cmp_opcode, const char *r1, const char *r2, const char *rdest);
iloc_op_t *iloc_make_cbr(const char *rcond, const char *ltrue, const char *lfalse);
iloc_op_t *iloc_make_jumpI(const char *label);
iloc_op_t *iloc_make_nop(const char *label); /* caso precisemos de rótulo solto */
iloc_op_t *iloc_make_halt(void);

#endif
