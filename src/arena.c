#include "internal.h"
#include <sys/mman.h>
#include <string.h>

#define NUM_ARENAS 8

static arena_t arenas[NUM_ARENAS];
static __thread int t_idx = -1;
static __thread tcache_t* tcache_ptr = NULL;

void* sys_alloc(size_t s) {
    void* p = mmap(NULL, s, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
    return (p == MAP_FAILED) ? NULL : p;
}

void sys_free(void* p, size_t s) { munmap(p, s); }

int get_size_class(size_t s) {
    if (s <= 16) return 0; if (s <= 32) return 1; if (s <= 64) return 2;
    if (s <= 128) return 3; if (s <= 256) return 4; if (s <= 512) return 5;
    if (s <= 1024) return 6; if (s <= 2048) return 7;
    return (s <= 4096) ? 8 : 9;
}

arena_t* get_thread_arena() {
    static bool init = false;
    static pthread_mutex_t lk = PTHREAD_MUTEX_INITIALIZER;
    if (!init) {
        pthread_mutex_lock(&lk);
        if (!init) {
            for (int i=0; i<NUM_ARENAS; i++) {
                pthread_mutex_init(&arenas[i].lock, NULL);
                memset(arenas[i].free_lists, 0, sizeof(arenas[i].free_lists));
            }
            init = true;
        }
        pthread_mutex_unlock(&lk);
    }
    if (t_idx == -1) t_idx = (int)(pthread_self() % NUM_ARENAS);
    return &arenas[t_idx];
}

tcache_t* get_tcache() {
    if (!tcache_ptr) {
        tcache_ptr = (tcache_t*)sys_alloc(sizeof(tcache_t));
        if (tcache_ptr) memset(tcache_ptr, 0, sizeof(tcache_t));
    }
    return tcache_ptr;
}
