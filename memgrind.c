#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "mymalloc.h"

/*void * mymalloc (size_t size, char *file, int line);
  void   myfree (void *ptr, char *file, int line);*/


  //allocate objects of sizes 8, 16, 32, 64, 128, 512, and 1025 bytes
    //then free in reverse order
//in a loop call mymalloc on n*2, then in another loop free all the objects allocated in reverse

void test1(){
    void *pointers[7];
    size_t sizes[] = {8,16,32,64,128,512,1024};

    for(int i = 0; i < 7; i++){
        pointers[i] = malloc(sizes[i]);
    }

    for (int i = 6; i >=0; i--){
        free(pointers[i]);
    }
}

//allocate 120 small objects, store pointers in array, use free to deallocate from 0 to n

//make a loop that allocates 120 objects and stores them in an array, then in another loop deallocate them
void test2(){
    void* pointers2[120];
    for(int i = 0; i < 120; i++){
        pointers2[i] = malloc(1);
    }

    for (int i = 0; i < 120; i++){
        free(pointers2[i]);
    }
}

//create an array of 120 pointer
    //make a random choice between allocating a 1byte object and adding its pointer to the array OR deallocating a random allocated object

    //initialize array of 120 pointers; use rand ()%2 which will choose 0 or 1; if 0 allocate, if 1 free

void test3(){
    void* pointers3[120];
    int totalAllocations = 0;
    int currAllocation = 0;

    while (totalAllocations < 120){
        int option = rand() % 2;
        if (option == 0){
            pointers3[currAllocation] = malloc(1);
            currAllocation++;
            totalAllocations++;
        }
        else if ((option ==1) && currAllocation > 0){
            currAllocation--;
            free(pointers3[currAllocation]);
        }
    }

    if(currAllocation > 0){
        while(currAllocation >0){
            free(pointers3[--currAllocation]);
        }
    }
}


//make an array of 50 bytes; choose a random size to allocate, if null allocat, if not free
void test4(){
    void *random[50] = {NULL};

    // 2. Run a set number of operations (e.g., 200 steps)
    for (int op = 0; op < 200; op++) {
        int i = rand() % 50;

        if (random[i] == NULL) {
            int size = (rand() % 128) + 1;
            random[i] = malloc(size);
        } else {
            free(random[i]);
            random[i] = NULL;
        }
    }

    // Clean up any remaining allocated pointers
    for (int i = 0; i < 50; i++) {
        if (random[i] != NULL) {
            free(random[i]);
            random[i] = NULL;
        }
    }
}



void test5() {
    void *ptrs[20] = {NULL};

    //allocate progressively larger blocks (10 to 200 bytes)
    for (int i = 0; i < 20; i++) {
        ptrs[i] = malloc((i + 1) * 10);
    }

    // free every odd-indexed block to create expanding gaps
    for (int i = 1; i < 20; i += 2) {
        if (ptrs[i] != NULL) {
            free(ptrs[i]);
            ptrs[i] = NULL;
        }
    }

    // fill the freed gaps with smaller allocations
    for (int i = 1; i < 20; i += 2) {
        ptrs[i] = malloc(8);
    }

    //free all remaining pointers to test total heap coalescing
    for (int i = 0; i < 20; i++) {
        if (ptrs[i] != NULL) {
            free(ptrs[i]);
            ptrs[i] = NULL;
        }
    }
}


int main(void){

    struct timeval startTime, endTime;
    void (*testArray[])() = {test1, test2, test3, test4, test5};

    for (int i = 0; i < 5; i++) {
        
        gettimeofday(&startTime, NULL);
    

        for (int j = 0; j < 50; j++) {
            testArray[i]();
        }

        gettimeofday(&endTime, NULL);

        double totalTime = (endTime.tv_sec - startTime.tv_sec) * 1000000.0 + (endTime.tv_usec - startTime.tv_usec);
        printf("Workload %d Average Time: %f microseconds\n", i + 1, totalTime / 50.0);
    
    }

    return 0;
}