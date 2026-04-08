#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000000

int main()
{
    double *A = malloc(N * sizeof(double));
    if(A == NULL){
        printf("malloc failed\n");
        return 1;
    }

    srand(42);
    for(int i = 0; i < N; i++)
        A[i] = (double)rand();

    double max_val = 0.0;
    double start_time = omp_get_wtime();
    #pragma omp parallel for reduction(max: max_val)
    for(int i = 0; i < N; i++)
        if(A[i] > max_val)
            max_val = A[i];

    double T = 0.8 * max_val;
    printf("Max value: %.4f\n", max_val);
    printf("Threshold: %.4f\n", T);

    double sum = 0.0;
    #pragma omp parallel for reduction(+: sum)
    for(int i = 0; i < N; i++)
        if(A[i] > T)
            sum += A[i];

    printf("Time: %.4f sec\n", omp_get_wtime() - start_time);
    printf("Filtered sum: %.4f\n", sum);

    free(A);
    return 0;
}
