# ======================================================================
# matmul.s - 汇编优化的浮点矩阵乘法 (x86-64, GNU assembler)
# 编译：as matmul.s -o matmul.o
# 使用 SSE 指令集进行浮点运算
# ======================================================================

.intel_syntax noprefix
.text
.globl asm_matmul_float

# void asm_matmul_float(float *dst, const float *srcA,
#                       const float *srcB, unsigned int N)
# x64 calling convention:
#   rcx = dst
#   rdx = srcA
#   r8  = srcB
#   r9  = N

asm_matmul_float:
    push    rbx
    push    r12
    push    r13
    push    r14
    push    r15

    # 检查 N 是否为 0
    test    r9d, r9d
    jz      .Ldone

    # rcx = dst, rdx = srcA, r8 = srcB, r9d = N
    xor     r10d, r10d          # r10d = i (行)

.Lrow_loop:
    xor     r11d, r11d          # r11d = j (列)

.Lcol_loop:
    # 计算 C[i][j] = sum(A[i][k] * B[k][j]), k=0..N-1
    xorps   xmm0, xmm0          # xmm0 = 0.0 (累加器)

    mov     r12d, r10d          # r12d = i
    imul    r12d, r9d           # r12d = i * N

    xor     r13d, r13d          # r13d = k

.Lk_loop:
    # 取 A[i][k]
    lea     eax, [r12d + r13d]  # eax = i*N + k
    movss   xmm1, [rdx + rax*4] # xmm1 = A[i][k]

    # 取 B[k][j]
    mov     r14d, r13d          # r14d = k
    imul    r14d, r9d           # r14d = k * N
    add     r14d, r11d          # r14d = k*N + j
    movss   xmm2, [r8 + r14*4]  # xmm2 = B[k][j]

    # sum += A[i][k] * B[k][j]
    mulss   xmm1, xmm2
    addss   xmm0, xmm1

    inc     r13d                # k++
    cmp     r13d, r9d
    jb      .Lk_loop

    # 存储结果到 C[i][j]
    mov     eax, r12d           # eax = i*N
    add     eax, r11d           # eax = i*N + j
    movss   [rcx + rax*4], xmm0

    inc     r11d                # j++
    cmp     r11d, r9d
    jb      .Lcol_loop

    inc     r10d                # i++
    cmp     r10d, r9d
    jb      .Lrow_loop

.Ldone:
    pop     r15
    pop     r14
    pop     r13
    pop     r12
    pop     rbx
    ret
