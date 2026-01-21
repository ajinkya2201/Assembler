#ifndef FUNCTION_H
#define FUNCTION_H

int is_register(const char *s);
int getRegisterCode(const char *reg);
int is_memory(const char *s);
void extract_register(const char *mem ,char *out);
int parse_sib(const char *mem,char *base,char *index,int *scale);
int is_immediate(const char *s);
void trim(char *s);
void to_lowercase(char *s);

/* existing instructions */
void use_mov(char *op1,char *op2);
void use_add(char *op1,char *op2);
void use_sub(char *op1,char *op2);
void use_cmp(char *op1,char *op2);

/* ===== ADDED ===== */
void use_push(char *op);
void use_pop(char *op);

#endif

