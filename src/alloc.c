#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>

#include "alloc.h"

typedef struct ChunkInfo{
    size_t size; // in bytes
    struct ChunkInfo *next;
} ChunkInfo_t;

ChunkInfo_t *free_head = NULL;

#define HEADER_SIZE sizeof(ChunkInfo_t)

void *my_malloc(size_t bytes){
    // TODO: Align bytes to 16 multiple

    static size_t PAGE_SIZE = 0;
    if(PAGE_SIZE == 0) {
        PAGE_SIZE = sysconf(_SC_PAGESIZE);
    }

    ChunkInfo_t *p;
    ChunkInfo_t *prev = NULL;
    const size_t size_with_header = bytes + HEADER_SIZE;

    for(p  = free_head; p != NULL && p->size < size_with_header; p = p->next) {
        prev = p;
    }

    if(p == NULL) {
        // Nothing free, need to request more memory
        
        size_t rounded_size = size_with_header + (PAGE_SIZE - (size_with_header % PAGE_SIZE));

        ChunkInfo_t *alloced = mmap(NULL, rounded_size, PROT_READ | PROT_WRITE,
                            MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        alloced->size = rounded_size - HEADER_SIZE;
        alloced->next = NULL;

        // Add to free list
        if(prev == NULL) {
            free_head = alloced;
        }
        else {
            prev->next = alloced;
        }
        p = alloced;
    }

    // Give the free chunk
    if(p->size - bytes <= HEADER_SIZE) {
        // Can't split
        if(prev == NULL) {
            free_head = NULL;
        }
        return (void*) (p + 1);
    }
    else {
        ChunkInfo_t *split = (ChunkInfo_t*) ((char*) p + size_with_header);
        split->size = p->size - size_with_header;
        split->next = p->next;

        p->size = bytes;

        if(prev) {
            prev->next = split;
        }
        else {
            free_head = split;
        }
        return (void*) (p + 1);
    }
}

void my_free(void *ptr){
    // TODO: Error handling if ptr is invalid
    // TODO: Colaesce adjacent free chunks

    ChunkInfo_t* chunk_ptr = (ChunkInfo_t*)ptr - 1;

    ChunkInfo_t *p, *prev;
    prev = NULL;

    // Add the chunk back to linked list -> find where to add it
    for(p = free_head; p != NULL && 
    (char*) (p+1) + p->size <= (char*)chunk_ptr;
    p = p->next) {
        prev = p;
    }

    // Put this chunk between prev and p

    if(p == NULL) {
        // Add to end of the linked list
        if(prev) {
            prev->next = chunk_ptr;
        }
        else {
            free_head = chunk_ptr;
        }
        chunk_ptr->next = NULL;
    }
    else {
        chunk_ptr->next = p;
        if(prev) {
            prev->next = chunk_ptr;
        }
        else {
            free_head = chunk_ptr;
        }
    }
}