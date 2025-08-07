#include "projectutility.h"
#include <math.h>
#include <stdio.h>
#include <sys/time.h>
#include <semaphore.h>
#include <pthread.h>
#include <string.h>
#include <stdlib.h>


pthread_mutex_t sortPrintMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mergePrintMutex = PTHREAD_MUTEX_INITIALIZER;

//STRUCTS
struct timeval start_time, end_time;
typedef struct{
    int *array;
    int l;
    int h;
    int ChunkNumber;
} sortargs;

typedef struct {
    int* A;
    int A_len;
    int* B;
    int B_len;
    int* Out;
    int start_k;
    int end_k;
    int ThreadNumber;
} MergeArgs;



//Functions
void Merge(int A[],int l,int mid,int h){
    int B[h+1];
    int i=l;
    int j=mid+1;
    int k=l;
    while(i<=mid && j<=h){
        if(A[i]<A[j]){
            B[k++]=A[i++];
        }else{
            B[k++]=A[j++];
        }
    }
    for(;i<=mid;i++){
        B[k++] = A[i];
    }
    for(;j<=h;j++){
        B[k++]=A[j];
    }
    for(i=l;i<=h;i++){
        A[i]=B[i];
    }
}

int binary_search(int* A, int len, int val) {
    int low = 0, high = len;
    while (low < high) {
        int mid = (low + high) / 2;
        if (A[mid] <= val)
            low = mid + 1;
        else
            high = mid;
    }
    return low;
}

void start_timer(){
    gettimeofday(&start_time, NULL);
}
void end_timer() {
    gettimeofday(&end_time, NULL);
    long seconds = end_time.tv_sec - start_time.tv_sec;
    long useconds = end_time.tv_usec - start_time.tv_usec;
    double elapsed = seconds + useconds / 1e6;
    printf("\n\n⏱️  Execution time: %.6f seconds\n", elapsed);
}
void printMergeArgs(MergeArgs* margs) {
    pthread_mutex_lock(&mergePrintMutex);

    FILE* mfile = fopen("merging.json","a");
    if (!mfile){
        perror("fopen");
        pthread_mutex_unlock(&mergePrintMutex);
        return;
    }
    fprintf(mfile,"\n  \"Thread_%d\": {\n",margs->ThreadNumber);
    fprintf(mfile,"  \"start_k\": %d,\n",margs->start_k);
    fprintf(mfile,"  \"end_k\": %d,\n",margs->end_k);
    fprintf(mfile,"  \"Partial_output\": [");
    for(int i=margs->start_k;i<margs->end_k;i++){
        fprintf(mfile,"%d",margs->Out[i]);
        if (i != (margs->end_k-1)) fprintf(mfile, ", ");
    }
    fprintf(mfile,"]\n  },\n");
    
    if(margs->ThreadNumber==2){
        fprintf(mfile,"  \"Final_Chunk\": [");
        int l = margs->A_len + margs->B_len;
        for(int i=0;i<l;i++){
            fprintf(mfile,"%d",margs->Out[i]);
            if (i != (l-1)) fprintf(mfile, ", ");
        }
        fprintf(mfile,"]\n  },\n");
    }
    fclose(mfile);

    pthread_mutex_unlock(&mergePrintMutex);
}
void consolePrintMergeArgs(MergeArgs* margs) {
    pthread_mutex_lock(&mergePrintMutex);

    printf("Thread_%d:\n", margs->ThreadNumber);
    printf("  start_k: %d\n", margs->start_k);
    printf("  end_k: %d\n", margs->end_k);

    printf("  Partial_output: [");
    for (int i = margs->start_k; i < margs->end_k; i++) {
        printf("%d", margs->Out[i]);
        if (i != margs->end_k - 1) printf(", ");
    }
    printf("]\n");

    if (margs->ThreadNumber == 2) {
        printf("  Final_Chunk: [");
        int l = margs->A_len + margs->B_len;
        for (int i = 0; i < l; i++) {
            printf("%d", margs->Out[i]);
            if (i != l - 1) printf(", ");
        }
        printf("]\n");
    }

    printf("\n");

    pthread_mutex_unlock(&mergePrintMutex);
}

void chunkMergingPrint(int *A,int *B,int A_len, int B_len){

    FILE* merge_file = fopen("merging.json","a");
    if (!merge_file) {
        perror("fopen");
        pthread_mutex_unlock(&mergePrintMutex);
        return;
    }
    fprintf(merge_file," {\n");
    fprintf(merge_file, "    \"A\": [");
    for(int i=0;i<A_len;i++){
        fprintf(merge_file,"%d",A[i]); 
        if (i != (A_len-1)) fprintf(merge_file, ", ");
    }
    fprintf(merge_file, "],\n");
    fprintf(merge_file, "    \"B\": [");
    for(int i=0;i<B_len;i++){
        fprintf(merge_file,"%d",B[i]); 
        if (i != (B_len-1)) fprintf(merge_file, ", ");
    }
    fprintf(merge_file, "],\n");
    fclose(merge_file);
}
void consoleChunkMergingPrint(int *A, int *B, int A_len, int B_len) {

    printf("Merging Chunks:\n");

    printf("  A: [");
    for (int i = 0; i < A_len; i++) {
        printf("%d", A[i]);
        if (i != A_len - 1) printf(", ");
    }
    printf("]\n");

    printf("  B: [");
    for (int i = 0; i < B_len; i++) {
        printf("%d", B[i]);
        if (i != B_len - 1) printf(", ");
    }
    printf("]\n\n");
}

void sortingPrint(sortargs *targs, int N, int num_workers) {
    pthread_mutex_lock(&sortPrintMutex);

    FILE *fp = fopen("sorting.json", "a");
    if (!fp) {
        perror("fopen");
        pthread_mutex_unlock(&sortPrintMutex);
        return;
    }

    fprintf(fp, "  {\n");
    fprintf(fp, "    \"L\": %d,\n", targs->l);
    fprintf(fp, "    \"H\": %d,\n", targs->h);
    fprintf(fp, "    \"Sorted_Chunk\": [");

    for (int i = targs->l; i <= targs->h; i++) {
        int val = targs->array[i - (targs->ChunkNumber * (N / num_workers))];
        fprintf(fp, "%d", val);
        if (i != targs->h) fprintf(fp, ", ");
    }

    fprintf(fp, "]\n  },\n");

    fclose(fp);
    pthread_mutex_unlock(&sortPrintMutex);
}
void consoleSortingPrint(sortargs *targs, int N, int num_workers) {
    pthread_mutex_lock(&sortPrintMutex);

    printf("Sorting Chunk:\n");
    printf("  L: %d\n", targs->l);
    printf("  H: %d\n", targs->h);
    printf("  Sorted_Chunk: [");

    for (int i = targs->l; i <= targs->h; i++) {
        int val = targs->array[i - (targs->ChunkNumber * (N / num_workers))];
        printf("%d", val);
        if (i != targs->h) printf(", ");
    }

    printf("]\n\n");

    pthread_mutex_unlock(&sortPrintMutex);
}


void clear_json_if_done(int done_execution, char *name) {
    if (done_execution == 1) {
        pthread_mutex_lock(&sortPrintMutex);

        FILE *fp = fopen(name, "w");
        if (fp) {
            fputs("", fp);  // Clear file content
            fclose(fp);
        } else {
            perror("fopen (clearing)");
        }

        pthread_mutex_unlock(&sortPrintMutex);
    }
}


void MergeSort(int A[], int l, int h) {
    if (l < h) {
        int mid = (l + h) / 2;
        MergeSort(A, l, mid);
        MergeSort(A, mid + 1, h);
        Merge(A, l, mid, h);
    }
}
