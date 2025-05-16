#include "my_compute.h"

float my_compute(int op1, char ch, int op2){
    switch(ch){
        case '+':
           return op1 + op2;
        case '-':
           return op1 - op2;
        case '*':
           return op1 * op2;
        case '/':
           if(op2 != 0){
               return (float)op1 / op2;
           }else{
               printf("Error: The divisor cannot be zero!\n");
               return -1;
           }
    
    }
}
