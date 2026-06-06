#ifndef MINIALLOC_H
#define MINIALLOC_H

#include <stddef.h>

/**
 * @brief High-performance memory allocator API
 */
void* minialloc_malloc(size_t size);
void minialloc_free(void* ptr);
void* minialloc_calloc(size_t nmemb, size_t size);
void* minialloc_realloc(void* ptr, size_t size);

#endif
