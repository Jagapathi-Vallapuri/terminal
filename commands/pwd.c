#include <unistd.h>
#include <stdio.h>

int main()
{
    char pwd[128];
    if (getcwd(pwd, sizeof(pwd)) == NULL)
    {
        printf("Error!!!\n");
        return 1;
    }
    printf("%s\n", pwd);
    return 0;
}