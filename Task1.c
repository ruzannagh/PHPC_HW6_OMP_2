#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000000

int main()
{
    long long total = 0;

    int *A = malloc(N * sizeof(int));
    if(A == NULL){
        printf("malloc failed\n");
        return 1;
    }

    srand(42);
    for(int i = 0; i < N; i++)
        A[i] = rand() % 256;

    int hist[256];
    for(int i = 0; i < 256; i++)
        hist[i] = 0;

    double start_time = omp_get_wtime();
    #pragma omp parallel for
    for(int i = 0; i < N; i++)
        hist[A[i]]++;
    printf("Naive time: %.4f sec\n", omp_get_wtime() - start_time);
    
    for(int i = 0; i < 256; i++) 
        total += hist[i];
    printf("Naive total count: %lld\n", total);


    for(int i = 0; i < 256; i++) 
        hist[i] = 0;

    start_time = omp_get_wtime();
    #pragma omp parallel for
    for(int i = 0; i < N; i++){
        #pragma omp critical
        hist[A[i]]++;
    }
    printf("Critical time: %.4f sec\n", omp_get_wtime() - start_time);

    total = 0;
    for (int i = 0; i < 256; i++) 
        total += hist[i];
    printf("Critical total count: %lld\n", total);


    for(int i = 0; i < 256; i++) 
        hist[i] = 0;

    start_time = omp_get_wtime();
    #pragma omp parallel for reduction(+: hist[:256])
    for(int i = 0; i < N; i++)
        hist[A[i]]++;
    printf("Reduction time: %.4f sec\n", omp_get_wtime() - start_time);

    total = 0;
    for(int i = 0; i < 256; i++)
        total += hist[i];
    printf("Reduction total count: %lld\n", total);

    free(A);
    return 0;
}
