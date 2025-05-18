#include <my_header.h>

int main(){                                  
    FILE *file = fopen("./1.txt", "w");
    const char *text = "I love you\n" "my biscuit\n";
    for(int i= 0; text[i] != '\0'; i++){
        fputc(text[i], file);
    }
    fflush(file);
    return 0;
}

