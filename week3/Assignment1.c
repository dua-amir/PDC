#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    long size;
    printf("Enter input size: ");
    scanf("%ld", &size);

    float *arr = (float*) malloc(size * sizeof(float));
    if (arr == NULL) {
        printf("Memory allocation failed for size %ld\n", size);
        return 1;
    }

    srand(time(NULL)); 

    clock_t start = clock();

    // Fill array one element at a time with random floats
    for (long i = 0; i < size; i++) {
        arr[i] = (float)rand() / RAND_MAX;
    }

    clock_t end = clock();

    double cpu_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Execution Time: %f seconds\n", cpu_time);

    free(arr);
    return 0;
}
