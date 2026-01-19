#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

#define N 1024  // Matrix size

int main(void)
{
    /* Allocate memory */
    size_t bytes = (size_t)N * N * sizeof(float);

    float *A = malloc(bytes);
    float *B = malloc(bytes);
    float *C = malloc(bytes);

    if (!A || !B || !C)
    {
        fprintf(stderr, "Memory allocation failed\n");
        free(A);
        free(B);
        free(C);
        return EXIT_FAILURE;
    }

    /* Seed RNG */
    srand((unsigned)time(NULL));

    /* Initialize matrices */
    printf("Initializing matrices of size %d x %d...\n", N, N);
    for (size_t i = 0; i < (size_t)N * N; i++)
    {
        A[i] = (float)(rand() % 100) / 10.0f;
        B[i] = (float)(rand() % 100) / 10.0f;
        C[i] = 0.0f;
    }

    /* Timing */
    struct timespec start_time, end_time;
    if (clock_gettime(CLOCK_MONOTONIC, &start_time) != 0)
    {
        perror("clock_gettime");
        return EXIT_FAILURE;
    }

    /* Matrix multiplication */
    for (size_t i = 0; i < N; i++)
    {
        for (size_t j = 0; j < N; j++)
        {
            float sum = 0.0f;
            for (size_t k = 0; k < N; k++)
            {
                sum += A[i * N + k] * B[k * N + j];
            }
            C[i * N + j] = sum;
        }
    }

    if (clock_gettime(CLOCK_MONOTONIC, &end_time) != 0)
    {
        perror("clock_gettime");
        return EXIT_FAILURE;
    }

    /* Time calculation (nanoseconds) */
    int64_t start_ns =
        (int64_t)start_time.tv_sec * 1000000000LL + start_time.tv_nsec;
    int64_t end_ns =
        (int64_t)end_time.tv_sec * 1000000000LL + end_time.tv_nsec;

    int64_t elapsed_ns = end_ns - start_ns;

    /* Output */
    printf("\n========== MATRIX MULTIPLICATION RESULTS ==========\n");
    printf("Matrix Size: %d x %d\n", N, N);
    printf("Total Multiplications: %lld\n",
           (long long)N * N * N);
    printf("Elapsed Time:\n");
    printf("  Nanoseconds : %lld ns\n", (long long)elapsed_ns);
    printf("  Milliseconds: %.3f ms\n", elapsed_ns / 1e6);
    printf("  Seconds     : %.6f s\n", elapsed_ns / 1e9);
    printf("==================================================\n");

    /* Verification output */
    printf("\nFirst 5x5 elements of matrix C:\n");
    for (size_t i = 0; i < 5; i++)
    {
        for (size_t j = 0; j < 5; j++)
        {
            printf("%8.2f ", C[i * N + j]);
        }
        printf("\n");
    }

    free(A);
    free(B);
    free(C);

    return EXIT_SUCCESS;
}
