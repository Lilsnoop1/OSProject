#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "projectutility.c"
#include <time.h>
#include <limits.h>
#define N 15

int GArray[N];
int num_workers = N/5;
int merging_done = 0;
int print;

pthread_mutex_t chunk_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t chunk_ready = PTHREAD_COND_INITIALIZER;
int *sortedChunks[N/5];
int sortedChunkSizes[N];
int sortedCount = 0;

void *sorterThread(void *args){
    sortargs *targs = (sortargs *)args;
    int l = targs->l - (targs->ChunkNumber * (N/num_workers));
    int h = targs->h - (targs->ChunkNumber * (N/num_workers));
    MergeSort(targs->array,l,h);
    print==0?sortingPrint(targs,N,num_workers):consoleSortingPrint(targs,N,num_workers);
    int i;
    pthread_mutex_lock(&chunk_mutex);
    sortedChunks[sortedCount] = targs->array;
    sortedChunkSizes[sortedCount] = targs->h - targs->l + 1;
    sortedCount++;
    if (sortedCount >= 2) {
        pthread_cond_signal(&chunk_ready);
    }
    pthread_mutex_unlock(&chunk_mutex);
    return NULL;
}

void* merge_section(void* args) {
    MergeArgs* margs = (MergeArgs*) args;
    int* A = margs->A;
    int* B = margs->B;
    int* Out = margs->Out;
    int A_len = margs->A_len;
    int B_len = margs->B_len;

    int total_len = A_len + B_len;

    for (int k = margs->start_k; k < margs->end_k; ++k) {
        int i_low = (k < B_len) ? 0 : k - B_len;
        int i_high = (k < A_len) ? k : A_len;
        int low = i_low, high = i_high;
        while (low < high) {
            int i = (low + high) / 2;
            int j = k - i;

            if (i < A_len && j > 0 && A[i] < B[j - 1]) {
                low = i + 1;
            } else {
                high = i;
            }
        }

        int i = low;
        int j = k - i;

        int val;
        if (i == A_len) {
            val = B[j];
        } else if (j == B_len) {
            val = A[i];
        } else {
            val = (A[i] <= B[j]) ? A[i] : B[j];
        }

        Out[k] = val;
    }
    print==0?printMergeArgs(margs):consolePrintMergeArgs(margs);

    return NULL;
}


void merge_two_chunks(int* A, int A_len, int* B, int B_len, int* Out) {
    int total_len = A_len + B_len;
    int num_threads = 2;
    pthread_t threads[num_threads];
    MergeArgs args[num_threads];
    print==0?chunkMergingPrint(A,B,A_len,B_len):consoleChunkMergingPrint(A,B,A_len,B_len);
    for (int i = 0; i < num_threads; ++i) {
        int start_k = (total_len * i) / num_threads;
        int end_k = (total_len * (i + 1)) / num_threads;
        args[i] = (MergeArgs){A, A_len, B, B_len, Out, start_k, end_k,i+1};
        pthread_create(&threads[i], NULL, merge_section, &args[i]);
    }

    for (int i = 0; i < num_threads; ++i){
        pthread_join(threads[i], NULL);
    }
}


void* mergerDispatcher(void* arg) {
    while (1) {
        pthread_mutex_lock(&chunk_mutex);
        while (sortedCount < 2) {
            pthread_cond_wait(&chunk_ready, &chunk_mutex);
        }
        if (merging_done) {
            pthread_mutex_unlock(&chunk_mutex);
            break;
        }
        int* A = sortedChunks[--sortedCount];
        int A_len = sortedChunkSizes[sortedCount];
        int* B = sortedChunks[--sortedCount];
        int B_len = sortedChunkSizes[sortedCount];
        pthread_mutex_unlock(&chunk_mutex);

        int* merged = malloc(sizeof(int) * (A_len + B_len));


        merge_two_chunks(A, A_len, B, B_len, merged);
        pthread_mutex_lock(&chunk_mutex);
        sortedChunks[sortedCount] = merged;
        sortedChunkSizes[sortedCount] = A_len + B_len;
        sortedCount++;
        if (sortedCount == 1) {
            pthread_mutex_unlock(&chunk_mutex);
            break;
        }

        pthread_mutex_unlock(&chunk_mutex);
    }
    return NULL;
}



int main(){
    // for (int i = 0; i < 10; i++) {
    //     int num = testingData[i];
    //     run_test(num, i);
    // }
    // for (int i = 0; i < 10; i++) {
    //     printf("N = %d: %.6f seconds\n", testingData[i], execTimes[i]);
    // }
    int done_execution = 1;
    print =0;

    clear_json_if_done(done_execution,"sorting.json");
    clear_json_if_done(done_execution,"merging.json");
    done_execution=0;
    FILE* f = fopen("sorting.json", "w");
    FILE* merge_file = fopen("merging.json","w");
    fprintf(f,"[\n");
    fprintf(merge_file,"[\n");
    fclose(f);
    fclose(merge_file);
    srand(0);
    int i;
    if(print==0){
        FILE *data = fopen("data.json","w");
        fprintf(data,"{\n");
        fprintf(data," \"Data\": [");
        for(i=0;i<N;i++){
        GArray[i]=(rand()%8000)+1;
        fprintf(data," %d",GArray[i]);
            if(i!=(N-1)){fprintf(data,",");}
        }
        fprintf(data,"]\n }");
        fclose(data);
    }else{
        printf("\nData: \n");
        for(i=0;i<N;i++){
        GArray[i]=(rand()%8000)+1;
            printf("%d ",GArray[i]);
        }
        printf("\n");
    }

    printf("\n");
    pthread_t sorters[num_workers];
    sortargs *args[num_workers];
    pthread_t dispatcher;
    start_timer();
    pthread_create(&dispatcher, NULL, mergerDispatcher, NULL);
    for (i = 0; i < num_workers; i++) {
        args[i] = malloc(sizeof(sortargs));
        args[i]->array = (int *) malloc(sizeof(int)*(N/num_workers));
        args[i]->l = i * (N/num_workers);
        args[i]->h = (i + 1) * (N / num_workers) - 1;
        args[i]->ChunkNumber=i;
        int j;
        for(j=args[i]->l;j<(args[i]->h)+1;j++){
            args[i]->array[j-(i*(N/num_workers))] = GArray[j];
        }
        pthread_create(&sorters[i], NULL, sorterThread, (void *)args[i]);
    }
    for(i=0;i<num_workers;i++){
        pthread_join(sorters[i],NULL);
    }
    pthread_join(dispatcher, NULL);
    end_timer();
    FILE* f2 = fopen("sorting.json", "r+");
    FILE* f2_merge = fopen("merging.json","r+");
    // Move to end - 2 (before last comma)
    fseek(f2, -2, SEEK_END);
    fprintf(f2, "\n]\n");
    fclose(f2);
    fseek(f2_merge, -2, SEEK_END);
    fprintf(f2_merge, "\n]\n");
    fclose(f2_merge);
    printf("\n\nResult: \n\n");
    for(i=0;i<N;i++){
        printf("%d ",sortedChunks[0][i]);
    }
    rename("sorting.json", "sortingvisualizer/public/sorting.json");
    rename("merging.json", "sortingvisualizer/public/merging.json");
    rename("data.json", "sortingvisualizer/public/data.json");

}
