# MiniAlloc

MiniAlloc is a high-performance, multi-threaded memory allocator written in C. It is designed for scalability and low latency, featuring an architecture inspired by modern allocators like jemalloc and tcmalloc.

## Features

- **Multiple Arenas**: Distributes allocation requests across 8 independent arenas to minimize lock contention.
- **Thread-Local Cache (TCACHE)**: Implements a lock-free fast-path for small allocations.
- **Segregated Free Lists**: Uses 10 size classes for small/medium allocations to provide O(1) time.
- **Large Object Handling**: Utilizes direct system mmap calls for very large objects.
- **Boundary Validation**: Includes magic number checks and 16-byte alignment.

## Performance Design

MiniAlloc prioritizes multi-threaded scalability. By assigning threads to specific arenas and providing a per-thread cache (TCACHE), it eliminates the global lock bottleneck.

### Allocation Strategy
1. **TCACHE Search**: Check thread-local cache (Zero locks).
2. **Arena Search**: Search assigned arena's segregated lists (Local lock).
3. **System Chunk**: Request 4MB chunk via mmap if needed.
4. **Direct Mapping**: Objects > 2MB use direct mmap.

## API Reference

```c
#include "minialloc.h"
void* minialloc_malloc(size_t size);
void minialloc_free(void* ptr);
void* minialloc_calloc(size_t nmemb, size_t size);
void* minialloc_realloc(void* ptr, size_t size);
```

## Building and Testing

```bash
gcc -Iinclude src/*.c tests/test_basic.c -o test_basic -lpthread
./test_basic
```
