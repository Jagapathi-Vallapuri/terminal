#include <stdlib.h>
#include <sys/stat.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: mkdir <name>\n");
        return 1;
    }

    if (mkdir(argv[1], S_IRWXU |
                           S_IRGRP |
                           S_IXGRP |
                           S_IROTH |
                           S_IXOTH) != 0)
    {
        perror("mkdir");
        return 1;
    }
    return 0;
}