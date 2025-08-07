#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include "projectutility.c"

#define N 500
#define num_workers (N / 5)
#define ROWS num_workers
#define COLS 5

typedef struct {
    int sortedarray[COLS];
    int l;
    int h;
} processsortargs;

void process_sort(int* global, processsortargs* args, int h, int l, int index) {
    args[index].h = h;
    args[index].l = l;
    for (int i = l; i <= h; i++) {
        args[index].sortedarray[i - l] = global[i];
    }
    MergeSort(args[index].sortedarray, 0, h - l);
}

void merge_two_arrays(int* A, int A_len, int* B, int B_len, int* Out) {
    int i = 0, j = 0, k = 0;
    
    while (i < A_len && j < B_len) {
        if (A[i] <= B[j]) {
            Out[k++] = A[i++];
        } else {
            Out[k++] = B[j++];
        }
    }
    
    while (i < A_len) {
        Out[k++] = A[i++];
    }
    while (j < B_len) {
        Out[k++] = B[j++];
    }
}

int main() {
    srand(0);
    int* shared_global = mmap(NULL, sizeof(int) * N, PROT_READ | PROT_WRITE,
                              MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    for (int i = 0; i < N; i++) {
        shared_global[i] = (rand() % 500) + 1;
        printf("%d ", shared_global[i]);
        fflush(stdout);
    }

    printf("\n");

    processsortargs* sorted_chunks = mmap(NULL, sizeof(processsortargs) * ROWS,
                                          PROT_READ | PROT_WRITE,
                                          MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    
    start_timer();
    for (int i = 0; i < num_workers; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            int l = i * COLS;
            int h = ((i + 1) * COLS) - 1;
            process_sort(shared_global, sorted_chunks, h, l, i);
            exit(0);
        }
    }

    for (int i = 0; i < num_workers; i++) {
        wait(NULL);
    }
    
    for(int i = 0; i < num_workers; i++){
        printf("\nSorted Chunk: %d\n", i+1);
        fflush(stdout);
        for(int j = 0; j < COLS; j++){
            printf("%d ", sorted_chunks[i].sortedarray[j]);
            fflush(stdout);
        }
    }
    
    int* final_array = malloc(N * sizeof(int));
    int current_size = COLS;
    
    for (int i = 0; i < COLS; i++) {
        final_array[i] = sorted_chunks[0].sortedarray[i];
    }
    
    for (int chunk = 1; chunk < num_workers; chunk++) {
        int* temp_array = malloc((current_size + COLS) * sizeof(int));
        merge_two_arrays(final_array, current_size, 
                        sorted_chunks[chunk].sortedarray, COLS, temp_array);
        for (int i = 0; i < current_size + COLS; i++) {
            final_array[i] = temp_array[i];
        }
        
        current_size += COLS;
        free(temp_array);
    }
    end_timer();

    printf("\nFinal Sorted Array:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", final_array[i]);
    }
    printf("\n");

    free(final_array);
    return 0;
}