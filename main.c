#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

extern void dot_product_asm(const float* a, const float* b, int n, float* sdot);

void dot_product_c(const float* a, const float* b, int n, float* sdot) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    *sdot = sum;
}

double get_time() {
#ifdef _WIN32
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return (double)count.QuadPart / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
#endif
}

int main() {
    int sizes[] = { 1 << 20, 1 << 24, 1 << 28 };
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    int runs = 20;

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        size_t bytes = (size_t)n * sizeof(float);

        float* vecA = (float*)malloc(bytes);
        float* vecB = (float*)malloc(bytes);
        if (!vecA || !vecB) {
            printf("Memory allocation failed for size %d (n=%d)\n", s, n);
            return 1;
        }

        for (int i = 0; i < n; i++) {
            vecA[i] = (float)(rand() % 100) / 10.0f;
            vecB[i] = (float)(rand() % 100) / 10.0f;
        }

        float result_c = 0.0f, result_asm = 0.0f;
        double start, end, time_c = 0.0, time_asm = 0.0;

        dot_product_c(vecA, vecB, n, &result_c);
        for (int r = 0; r < runs; r++) {
            start = get_time();
            dot_product_c(vecA, vecB, n, &result_c);
            end = get_time();
            time_c += (end - start);
        }
        time_c /= runs;

        dot_product_asm(vecA, vecB, n, &result_asm);
        for (int r = 0; r < runs; r++) {
            start = get_time();
            dot_product_asm(vecA, vecB, n, &result_asm);
            end = get_time();
            time_asm += (end - start);
        }
        time_asm /= runs;

        float diff = fabsf(result_c - result_asm);
        float tolerance = 1e-3f * (fabsf(result_c) > 1.0f ? fabsf(result_c) : 1.0f);
        int correct = (diff <= tolerance);

        printf("Vector Size: 2^%d (n = %d)\n\n", (int)(log2(n)), n);
        printf("C Result:       %.4f\n", result_c);
        printf("ASM Result:     %.4f\n", result_asm);
        printf("Correctness:    %s (diff: %f)\n", correct ? "PASS" : "FAIL", diff);
        printf("C Time (avg):   %.6f sec\n", time_c);
        printf("ASM Time (avg): %.6f sec\n", time_asm);
        printf("Speedup:        %.2fx\n", time_c / time_asm);

        free(vecA);
        free(vecB);
    }
    return 0;
}