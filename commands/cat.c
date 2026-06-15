#include <stdlib.h>
#include <stdio.h>

int main(int argc, char* argv[]){
    if(argc > 2){
        printf("Usage: cat <filename>\n");
        return 1;
    }
    char buffer[128];
    if(argc == 1){
        while(fgets(buffer, 128, stdin)){
            printf("%s", buffer);
        }
        return 0;
    }
    
    FILE* fptr;
    fptr = fopen(argv[1], "r");
    if(fptr == NULL){
        perror("cat");
        return 1;
    }
    
    while(fgets(buffer, 128, fptr)){
        printf("%s", buffer);
    }
    fclose(fptr);
    return 0;
}