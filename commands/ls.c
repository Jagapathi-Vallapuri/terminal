#include <stdio.h>
#include <dirent.h>
#include <string.h>

char *get_type(unsigned char type)
{
    switch (type)
    {
    case DT_DIR:
        return "DIR";

    case DT_REG:
        return "FILE";

    case DT_LNK:
        return "LINK";

    default:
        return "UNKNOWN";
    }
}

int main(int argc, char *argv[])
{
    struct dirent *de;
    DIR *dir = opendir(".");
    if (dir == NULL)
    {
        perror("opendir");
        return 1;
    }
    if (argc == 1)
    {
        while ((de = readdir(dir)) != NULL)
        {
            printf("%s ", de->d_name);
        }
        printf("\n");
    }
    else if (argc == 2 && strcmp(argv[1], "-l") == 0)
    {

        printf("%-15s %-25s %-10s\n", "Inode number", "Name", "Type");
        while ((de = readdir(dir)) != NULL)
        {
            printf(
                "%-15lu %-25s %-10s\n",
                de->d_ino,
                de->d_name,
                get_type(de->d_type));
        }
    }
    else
    {
        printf("Unknown option: %s\n",argv[1]);
        closedir(dir);

        return 1;
    }

    closedir(dir);
    return 0;
}