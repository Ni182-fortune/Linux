#include "my_compute.h"

int main(void){
    char ch;
    int op1, op2;
    do{
        printf("Please input operation expression:\n");
        scanf("%d %c %d", &op1, &ch, &op2);
        float result = my_compute(op1, ch, op2);
        printf("result = %.2f\n", result);
        while(getchar() != '\n');
    }while( ch == '+' || ch == '-' || ch == '*' || ch == '/' );
    return 0;
}

