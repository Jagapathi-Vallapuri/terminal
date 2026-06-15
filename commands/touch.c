#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: touch <filename>\n");
        return 1;
    }
    FILE *fptr;

    fptr = fopen(argv[1], "a");
    if (fptr == NULL)
    {
        perror("touch");
        return 1;
    }
    fclose(fptr);
    return 0;
}