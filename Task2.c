#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <omp.h>
#include <math.h>

#define N 50000000

int main()
{
    double min_diff = DBL_MAX;

    double *A = malloc(N * sizeof(double));
    if(A == NULL){
        printf("malloc failed\n");
        return 1;
    }

    srand(42);
    for(int i = 0; i < N; i++)
        A[i] = (double)rand();

    double start_time = omp_get_wtime();
    #pragma omp parallel for reduction(min: min_diff)
    for(int i = 1; i < N; i++){
        double diff = fabs(A[i] - A[i - 1]);  
        
        if(diff < min_diff)
            min_diff = diff;
    }

    printf("Time: %.4f sec\n", omp_get_wtime() - start_time);
    printf("Minimum difference: %.10f\n", min_diff);

    free(A);
    return 0;
}
