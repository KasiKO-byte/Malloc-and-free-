#include "mymalloc.h"
#include <stdio.h>
#include <stdlib.h>

#define MEMLENGTH 4096



//
static union {
    char bytes[MEMLENGTH];  //heap array named "bytes" which has a size of 4096 bytes
    double not_used;    //for the memory alignment (rounding up by multiple of 8)
} heap;


// tracks whether heap has been initialized yet
static int initialized = 0;

typedef struct Header{
        size_t chunkSize;
        int isAllocated;
    } Header;

 

//Helper function to simplify leakDetection, increments leaked bytes & objects for current chunk
static void leakTracker(struct Header *currentHeader, int *leakedObjects, size_t *leakedBytes) {
    if (currentHeader->isAllocated) {
        (*leakedObjects)++;
        (*leakedBytes) += currentHeader->chunkSize - sizeof(struct Header); 
    }
}

/* checks if any chunks are allocated. 
If detected, prints to standard error with allocated chunks and their total size in bytes. 
For example, "mymalloc: 128 bytes leaked in 14 objects." */
static void leakDetection(){

    // current points to beginning of the current chunk in the array
    // header interprets the header of the current chunk
    char *current = heap.bytes;
    struct Header *currentHeader = (struct Header *) current;

    //use counters to keep track of bytes leaked and objects
    int leakedObjects = 0;
    size_t leakedBytes = 0;

    //if heap is empty end detection, if not empty, then loop through heap 
    if ((currentHeader->isAllocated == 0) && (currentHeader->chunkSize == 4096)){
        return;
    }else {
        // as long current is not at end of the heap array, run leakTracker and go to next Header
        while (current < heap.bytes + MEMLENGTH) {
            leakTracker(currentHeader, &leakedObjects, &leakedBytes);
            current += currentHeader->chunkSize;
            currentHeader = (struct Header *) current;
        }
        // prints out a standard error with leaked bytes and objects
        fprintf(stderr, "mymalloc: %zu bytes leaked in %d objects.\n", leakedBytes, leakedObjects);
    }    
}

static void heapInitialization(){       //sets up the information for the header of the chunk, how big is it and is it allocated
    struct Header *initialize = (struct Header *) heap.bytes;

    initialize->chunkSize = MEMLENGTH;
    initialize->isAllocated = 0;

    atexit(leakDetection);

    initialized = 1;

}

// find free chunk, split as needed, return pointer to payload
void *mymalloc(size_t size, char *file, int line) {     //size = requested byte size; file = where the function was called; line = the line it was called in

    if (initialized == 0) {
        heapInitialization();
    }

    if (size == 0) {
        return NULL;
    }

    size_t roundedSize = (((size + 7) / 8) * 8) + sizeof(struct Header);

    char *current = heap.bytes;
    struct Header *currentHeader = (struct Header *) current;

    while (current < heap.bytes + MEMLENGTH) {
        if (currentHeader->isAllocated == 0 && currentHeader->chunkSize >= roundedSize) {
            size_t unused = currentHeader->chunkSize - roundedSize;

            // turn unused space into new chunk
            if (unused >= sizeof(struct Header) + 8) {
                struct Header *nextHeader = (struct Header *)(current + roundedSize);
                nextHeader->chunkSize = unused;
                nextHeader->isAllocated = 0;
                currentHeader->chunkSize = roundedSize;
            }

            currentHeader->isAllocated = 1;
            return (void *)(current + sizeof(struct Header));

        } else {
            current += currentHeader->chunkSize;
            currentHeader = (struct Header *) current;
        }
    }

    fprintf(stderr, "malloc: Unable to allocate %zu bytes (%s:%d)\n", size, file, line);
    return NULL;
}

// indicate chunk as free, detect incorrect pointers, coalesces adjacent free chunks into one free chunk
void myfree(void *ptr, char *file, int line) {

    if (initialized == 0) heapInitialization();

    if (ptr == NULL) {
        fprintf(stderr, "free: Inappropriate pointer (%s:%d)\n", file, line);
        exit(2);
    }

    //check pointer exists by searching the heap
    char *current = heap.bytes;
    struct Header *header = NULL;
    struct Header *prevHeader = NULL;

    while (current < heap.bytes + MEMLENGTH) {
        struct Header *currHeader = (Header *)current;
        if ((void *)(current + sizeof(Header)) == ptr) {
            header = currHeader;
            break;
        }
        prevHeader = currHeader;
        current += currHeader->chunkSize;
    }

    if (header == NULL) {
        fprintf(stderr, "free: Inappropriate pointer (%s:%d)\n", file, line);
        exit(2);
    }

    if (header->isAllocated == 0) {
        fprintf(stderr, "free: Inappropriate pointer (%s:%d)\n", file, line);
        exit(2);
    }

    header->isAllocated = 0;

    // coalesce with next block if free
    struct Header *nextHeader = (Header *)((char *)header + header->chunkSize);
    if ((char *)nextHeader < heap.bytes + MEMLENGTH && nextHeader->isAllocated == 0) {
        header->chunkSize += nextHeader->chunkSize;
    }

    // coalesce with previous block if free
    if (prevHeader != NULL && prevHeader->isAllocated == 0) {
        prevHeader->chunkSize += header->chunkSize;
    }
}