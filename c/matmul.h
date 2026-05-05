#ifndef MATMUL_H
#define MATMUL_H

/**
 * 矩阵乘法：C = A × B
 * 参数：
 *   dst   - 结果矩阵 C（N×N，float类型）
 *   srcA  - 输入矩阵 A（N×N，float类型）
 *   srcB  - 输入矩阵 B（N×N，float类型）
 *   N     - 矩阵维度
 */
extern void asm_matmul_float(
    float *dst,
    const float *srcA,
    const float *srcB,
    unsigned int N
);

#endif /* MATMUL_H */
