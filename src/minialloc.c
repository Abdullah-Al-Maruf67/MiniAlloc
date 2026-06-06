#include "minialloc.h"
#include "internal.h"
#include <string.h>

static void add_to_free_list(arena_t* a, block_header_t* b) {
    int sc = get_size_class(b->size);
    b->next = a->free_lists[sc]; b->prev = NULL;
    if (a->free_lists[sc]) a->free_lists[sc]->prev = b;
    a->free_lists[sc] = b; b->is_free = true;
}

static void remove_from_free_list(arena_t* a, block_header_t* b) {
    int sc = get_size_class(b->size);
    if (b->prev) b->prev->next = b->next; else a->free_lists[sc] = b->next;
    if (b->next) b->next->prev = b->prev;
}

void* minialloc_malloc(size_t s) {
    if (s == 0) return NULL;
    size_t ts = ALIGN(s + BLOCK_HEADER_SIZE);
    int sc = get_size_class(ts);

    if (ts <= MAX_TCACHE_SIZE) {
        tcache_t* tc = get_tcache();
        if (tc && tc->bin[sc]) {
            block_header_t* b = tc->bin[sc];
            tc->bin[sc] = b->next;
            tc->counts[sc]--;
            b->is_free = false;
            return (char*)b + BLOCK_HEADER_SIZE;
        }
    }

    if (ts > CHUNK_SIZE / 2) {
        block_header_t* b = sys_alloc(ts);
        if (!b) return NULL;
        b->size = ts; b->is_free = false; b->magic = MAGIC_NUMBER;
        return (char*)b + BLOCK_HEADER_SIZE;
    }

    arena_t* a = get_thread_arena();
    pthread_mutex_lock(&a->lock);
    block_header_t* b = NULL;
    for (int i = sc; i < NUM_SIZE_CLASSES; i++) {
        b = a->free_lists[i];
        while (b) { if (b->size >= ts) goto found; b = b->next; }
    }
    b = sys_alloc(CHUNK_SIZE);
    if (!b) { pthread_mutex_unlock(&a->lock); return NULL; }
    b->size = CHUNK_SIZE; b->magic = MAGIC_NUMBER; add_to_free_list(a, b);
found:
    remove_from_free_list(a, b);
    if (b->size >= ts + BLOCK_HEADER_SIZE + ALIGNMENT) {
        block_header_t* nb = (block_header_t*)((char*)b + ts);
        nb->size = b->size - ts; nb->magic = MAGIC_NUMBER; nb->is_free = true;
        add_to_free_list(a, nb);
        b->size = ts;
    }
    b->is_free = false;
    pthread_mutex_unlock(&a->lock);
    return (char*)b + BLOCK_HEADER_SIZE;
}

void minialloc_free(void* p) {
    if (!p) return;
    block_header_t* b = (block_header_t*)((char*)p - BLOCK_HEADER_SIZE);
    if (b->magic != MAGIC_NUMBER) return;

    if (b->size <= MAX_TCACHE_SIZE) {
        tcache_t* tc = get_tcache();
        int sc = get_size_class(b->size);
        if (tc && tc->counts[sc] < TCACHE_MAX_ENTRIES) {
            b->next = tc->bin[sc];
            tc->bin[sc] = b;
            tc->counts[sc]++;
            b->is_free = true;
            return;
        }
    }

    if (b->size > CHUNK_SIZE / 2) { sys_free(b, b->size); return; }
    arena_t* a = get_thread_arena();
    pthread_mutex_lock(&a->lock);
    add_to_free_list(a, b);
    pthread_mutex_unlock(&a->lock);
}

void* minialloc_calloc(size_t n, size_t s) {
    void* p = minialloc_malloc(n * s);
    if (p) memset(p, 0, n * s);
    return p;
}

void* minialloc_realloc(void* p, size_t s) {
    if (!p) return minialloc_malloc(s);
    block_header_t* b = (block_header_t*)((char*)p - BLOCK_HEADER_SIZE);
    if (b->size >= s + BLOCK_HEADER_SIZE) return p;
    void* np = minialloc_malloc(s);
    if (np) { memcpy(np, p, b->size - BLOCK_HEADER_SIZE); minialloc_free(p); }
    return np;
}
