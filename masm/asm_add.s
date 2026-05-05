.intel_syntax noprefix
.text
.globl asm_add

asm_add:
    lea eax, [ecx + edx]
    ret
