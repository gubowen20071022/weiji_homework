#include <stdio.h>

extern int asm_add(int a, int b);

int main(void)
{
    int a = 12;
    int b = 30;
    int result = asm_add(a, b);

    printf("a = %d, b = %d\n", a, b);
    printf("asm_add(a, b) = %d\n", result);
    printf("Press Enter to exit...\n");
    getchar();
    return 0;
}
