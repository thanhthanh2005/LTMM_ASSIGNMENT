#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdio.h>
int my_strlen(const char *str);
void my_cpy(void *dst, const void *src, size_t n);
int my_cmp(const void *dst, const void *src, size_t n);
#endif