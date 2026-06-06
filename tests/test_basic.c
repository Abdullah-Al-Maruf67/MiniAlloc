#include "minialloc.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>
int main() {
    printf("Test: MiniAlloc basic\n");
    void* p1 = minialloc_malloc(100); assert(p1);
    strcpy(p1, "MiniAlloc"); printf("p1: %s\n", (char*)p1);
    void* p2 = minialloc_malloc(200); assert(p2);
    minialloc_free(p1); minialloc_free(p2);
    printf("Test: MiniAlloc realloc\n");
    void* p3 = minialloc_malloc(10); strcpy(p3, "123");
    p3 = minialloc_realloc(p3, 100); assert(p3 && !strcmp(p3, "123"));
    minialloc_free(p3);
    printf("Success!\n"); return 0;
}
