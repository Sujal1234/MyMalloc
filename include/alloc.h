#ifndef ALLOC_H
#define ALLOC_H
#include <stddef.h>

void *my_malloc(size_t bytes);
void my_free(void *ptr);

#endif