#include "printf.h"
#include "add.h"
#include "multiply.h"

int main()
{
    my_printf();
    int num1 = my_add(10, 20);
    int num2 = my_multiply(4, 5);
    printf("num1 = %d, num2 = %d\n", num1, num2);
    return 0;
}

