#pragma once
#include <stddef.h>
typedef struct File FILE;
#define EOF (-1)
void *tb_malloc(size_t);
void *tb_realloc(void *,size_t);
void tb_free(void *);
size_t tb_strlen(const char *);
char *tb_strcat(char *,const char *);
char *tb_strcpy(char *,const char *);
char *tb_strchr(const char *,int);
int tb_strcmp(const char *,const char *);
int tb_strncmp(const char *,const char *,size_t);
int tb_atoi(const char *);
int tb_toupper(int);
int tb_sscanf(const char *,const char *,int *);
FILE *tb_fopen(const char *,const char *);
void tb_fclose(FILE *);
int tb_fgetc(FILE *);
int tb_ungetc(int,FILE *);
void tb_printf(const char *,...);
void tb_fprintf(FILE *,const char *,const char *);
void tb_sprintf(char *,const char *,...);
int tb_getchar(void);
void tb_escape(char **,const char *);
_Noreturn void tb_exit(int);
