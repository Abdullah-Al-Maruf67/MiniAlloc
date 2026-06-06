#include "minialloc.h"
#include <stdio.h>
#include <pthread.h>
#include <assert.h>
#include <stdlib.h>

#define NUM_THREADS 8
#define ALLOCS_PER_THREAD 1000

void* thread_func(void* arg) {
    void* ptrs[ALLOCS_PER_THREAD];
    for (int i = 0; i < ALLOCS_PER_THREAD; i++) {
        ptrs[i] = minialloc_malloc((rand() % 1024) + 1);
        assert(ptrs[i]);
    }
    for (int i = 0; i < ALLOCS_PER_THREAD; i++) {
        minialloc_free(ptrs[i]);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    printf("Running MT test for MiniAlloc with %d threads...\n", NUM_THREADS);
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("MT test success!\n");
    return 0;
}
