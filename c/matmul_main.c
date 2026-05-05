/**
 * 程序：汇编与C语言混合编程 —— 矩阵乘法
 * 生成测试数据，调用汇编优化的矩阵乘法，验证结果
 *
 * 编译命令（MinGW-w64）：
 *   gcc -c matmul_main.c -o matmul_main.o
 *   as matmul.s -o matmul.o
 *   gcc matmul_main.o matmul.o -o matmul.exe
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "matmul.h"

#define N 128           // 矩阵维度（128×128）

// C语言版本矩阵乘法（用于对比验证）
void c_matmul_float(float *dst, const float *srcA,
                    const float *srcB, unsigned int n)
{
    unsigned int i, j, k;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            float sum = 0.0f;
            for (k = 0; k < n; k++) {
                sum += srcA[i * n + k] * srcB[k * n + j];
            }
            dst[i * n + j] = sum;
        }
    }
}

// 初始化矩阵数据
void init_matrix(float *mat, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n * n; i++) {
        mat[i] = (float)(rand() % 100) / 10.0f;
    }
}

// 比较两个矩阵是否近似相等
int compare_matrices(const float *a, const float *b,
                     unsigned int n, float epsilon)
{
    unsigned int i;
    for (i = 0; i < n * n; i++) {
        if (fabsf((double)(a[i] - b[i])) > epsilon) {
            printf("Mismatch at [%u]: C_ref=%.6f, C_asm=%.6f\n",
                   i, a[i], b[i]);
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    clock_t start, end;
    double time_c, time_asm;

    printf("============================================\n");
    printf("  Assembly & C Mixed Programming Demo\n");
    printf("  Matrix Multiplication Benchmark (%dx%d)\n", N, N);
    printf("============================================\n\n");

    // 分配矩阵内存
    size_t mat_size = (size_t)N * N * sizeof(float);
    float *A = (float *)malloc(mat_size);
    float *B = (float *)malloc(mat_size);
    float *C_ref = (float *)malloc(mat_size);   // C版本结果
    float *C_asm = (float *)malloc(mat_size);   // 汇编版本结果

    if (!A || !B || !C_ref || !C_asm) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // 初始化矩阵
    srand((unsigned int)time(NULL));
    init_matrix(A, N);
    init_matrix(B, N);

    // === C版本计时 ===
    printf("[1/2] Running C version matrix multiplication...\n");
    start = clock();
    c_matmul_float(C_ref, A, B, N);
    end = clock();
    time_c = (double)(end - start) / CLOCKS_PER_SEC;
    printf("      C version completed in %.4f seconds.\n\n", time_c);

    // === 汇编版本计时 ===
    printf("[2/2] Running Assembly-optimized matrix multiplication...\n");
    start = clock();
    asm_matmul_float(C_asm, A, B, N);
    end = clock();
    time_asm = (double)(end - start) / CLOCKS_PER_SEC;
    printf("      ASM version completed in %.4f seconds.\n\n", time_asm);

    // === 验证结果 ===
    printf("Verifying correctness...\n");
    if (compare_matrices(C_ref, C_asm, N, 0.01f)) {
        printf("  [OK] All results match! ASM implementation is correct.\n");
        printf("  Performance ratio: C/ASM = %.2fx\n", time_c / time_asm);
        if (time_asm < time_c) {
            printf("  ASM version is faster!\n");
        } else {
            printf("  C version is faster (expected for non-optimized ASM).\n");
        }
    } else {
        printf("  [FAIL] Results mismatch! Debug needed.\n");
    }

    // 清理
    free(A);
    free(B);
    free(C_ref);
    free(C_asm);

    printf("\nPress Enter to exit...\n");
    getchar();
    return 0;
}
