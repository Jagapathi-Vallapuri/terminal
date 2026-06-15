#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>

void run_command(char *path, char *argv[], char *input, char *output, char *error)
{
    pid_t pid = fork();
    if (pid == 0)
    {
        if (input)
        {
            int fd = open(input, O_RDONLY);
            if (fd < 0)
            {
                perror("open");
                _exit(1);
            }
            if (dup2(fd, STDIN_FILENO) < 0)
            {
                perror("dup2");
                _exit(1);
            }
            close(fd);
        }
        if (output)
        {
            int fd = open(output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror("open");
                _exit(1);
            }
            if (dup2(fd, STDOUT_FILENO) < 0)
            {
                perror("dup2");
                _exit(1);
            }
            close(fd);
        }
        if (error)
        {
            int fd = open(error, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror("open");
                _exit(1);
            }
            if (dup2(fd, STDERR_FILENO) < 0)
            {
                perror("dup2");
                _exit(1);
            }
            close(fd);
        }
        execv(path, argv);
        perror("exec failed");
        _exit(1);
    }
    else if (pid < 0)
    {
        perror("fork");
    }
    else
    {
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status))
        {
            int code = WEXITSTATUS(status);
            if (code != 0)
            {
                printf("Command exited with %d\n", code);
            }
        }
    }

    return;
}

void split_pipe(char* buffer, char* commands[16]){
    char * token = strtok(buffer, "|");
    int i = 0;
    while(token != NULL && i < 15){
        strcpy(commands[i++], token);
        token = strtok(NULL, "|");
    }
    commands[i] = NULL;

}

void parse(char *buffer, char *argv[16], char **input_file, char **output_file, char **error_file)
{
    char *token = strtok(buffer, " ");
    int flag = -1;
    int i = 0;
    while (token != NULL && i < 15)
    {

        if (strcmp(token, "<") == 0)
        {
            *input_file = strtok(NULL, " ");
        }
        else if (strcmp(token, ">") == 0)
        {
            *output_file = strtok(NULL, " ");
        }
        else if (strcmp(token, "2>") == 0)
            *error_file = strtok(NULL, " ");
        else
        {
            argv[i++] = token;
        }

        token = strtok(NULL, " ");
    }
    argv[i] = NULL;

    return;
}

int main()
{
    char *base = "/home/jagapathi-vallapuri/Desktop/Projects/low-level/commands/";
    char buffer[128];
    char *history[15] = {NULL};
    int history_count = 0;
    while (1)
    {
        printf(">");
        fflush(stdout);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            break;
        buffer[strcspn(buffer, "\n")] = '\0';
        if (strcmp(buffer, "exit") == 0)
            break;
        int history_idx = history_count % 15;
        if (history[history_idx] != NULL)
        {
            free(history[history_idx]);
        }
        history[history_idx] = malloc(strlen(buffer) + 1);
        strcpy(history[history_idx], buffer);
        history_count++;

        char* commands[16];
        split_pipe(buffer, commands);

        char *arguments[16];
        char *input_file = NULL, *output_file = NULL, *error_file = NULL;
        parse(buffer, arguments, &input_file, &output_file, &error_file);

        if (arguments[0] == NULL)
            continue;
        if (strcmp(arguments[0], "clear") == 0)
        {
            printf("\033[2J\033[H");
            fflush(stdout);
        }
        else if (strcmp(arguments[0], "ls") == 0)
        {
            char path[256];

            snprintf(
                path,
                sizeof(path),
                "%sls",
                base);

            run_command(path, arguments, input_file, output_file, error_file);
        }
        else if (strcmp(arguments[0], "pwd") == 0)
        {
            char path[256];

            snprintf(
                path,
                sizeof(path),
                "%spwd",
                base);

            run_command(path, arguments, input_file, output_file, error_file);
        }
        else if (strcmp(arguments[0], "cd") == 0)
        {
            char *path;
            if (arguments[1] == NULL)
                path = getenv("HOME");
            else
            {
                path = arguments[1];
            }

            if (chdir(path) != 0)
            {
                perror("chdir");
            }
        }
        else if (strcmp(arguments[0], "cat") == 0)
        {
            char path[256];
            snprintf(path, sizeof(path), "%scat", base);
            run_command(path, arguments, input_file, output_file, error_file);
        }
        else if (strcmp(arguments[0], "touch") == 0)
        {
            char path[256];
            snprintf(
                path,
                sizeof(path),
                "%stouch",
                base);
            run_command(path, arguments, input_file, output_file, error_file);
        }
        else if (strcmp(arguments[0], "history") == 0)
        {
            int l = history_count < 15 ? history_count : 15;
            for (int i = 0; i < l; i++)
            {
                if (history[i])
                    printf("%d %s\n", i + 1, history[i]);
            }
        }
        else if (strcmp(arguments[0], "mkdir") == 0)
        {
            char path[256];
            snprintf(path, sizeof(path), "%smkdir", base);
            run_command(path, arguments, input_file, output_file, error_file);
        }

    }
    return 0;
}