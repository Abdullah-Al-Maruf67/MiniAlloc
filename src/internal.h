#ifndef INTERNAL_H
#define INTERNAL_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <pthread.h>

#define ALIGNMENT 16
#define ALIGN(size) (((size) + (ALIGNMENT-1)) & ~(ALIGNMENT-1))
#define CHUNK_SIZE (4 * 1024 * 1024)
#define NUM_SIZE_CLASSES 16
#define TCACHE_MAX_ENTRIES 16
#define MAX_TCACHE_SIZE 1024

typedef struct block_header {
    size_t size;
    bool is_free;
    struct block_header *next, *prev;
    uint32_t magic;
} block_header_t;

#define BLOCK_HEADER_SIZE ALIGN(sizeof(block_header_t))
#define MAGIC_NUMBER 0x4D494E49 // "MINI"

typedef struct {
    pthread_mutex_t lock;
    block_header_t* free_lists[NUM_SIZE_CLASSES];
    size_t usage;
} arena_t;

typedef struct {
    block_header_t* bin[NUM_SIZE_CLASSES];
    int counts[NUM_SIZE_CLASSES];
} tcache_t;

void* sys_alloc(size_t size);
void sys_free(void* ptr, size_t size);
int get_size_class(size_t size);
arena_t* get_thread_arena(void);
tcache_t* get_tcache(void);

#endif
