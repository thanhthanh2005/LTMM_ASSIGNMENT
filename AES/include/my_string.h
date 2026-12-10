#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdio.h>
int my_strlen(char *str);
void my_cpy(void *dst, void *src, size_t n);
int my_cmp(void *dst, void *src, size_t n);
#endif