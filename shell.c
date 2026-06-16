#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <fcntl.h>


#define COMMAND_DIR \
"/home/jagapathi-vallapuri/Desktop/Projects/low-level/terminal/commands/"
#define HISTORY_SIZE 16
#define BUFFER_SIZE 256
#define MAX_ARGS 16
#define PATH_SIZE 256


typedef struct{
    char* argv[MAX_ARGS];
    char* input;
    char* output;
    char* error;
} Command;



void run_command(char *path, Command* cmd)
{
    pid_t pid = fork();
    if (pid == 0)
    {
        if (cmd->input)
        {
            int fd = open(cmd->input, O_RDONLY);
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
        if (cmd->output)
        {
            int fd = open(cmd->output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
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
        if (cmd->error)
        {
            int fd = open(cmd->error, O_WRONLY | O_CREAT | O_TRUNC, 0644);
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
        execv(path, cmd->argv);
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

void split_pipe(char* buffer, char* commands[MAX_ARGS]){
    char * token = strtok(buffer, "|");
    int i = 0;
    while(token != NULL && i < MAX_ARGS){
        strcpy(commands[i++], token);
        token = strtok(NULL, "|");
    }
    commands[i] = NULL;

}

void parse(char *buffer, Command* cmd)
{
    char *token = strtok(buffer, " ");
    int i = 0;
    while (token != NULL && i < MAX_ARGS - 1)
    {

        if (strcmp(token, "<") == 0)
        {
            cmd->input = strtok(NULL, " ");
        }
        else if (strcmp(token, ">") == 0)
        {
            cmd->output = strtok(NULL, " ");
        }
        else if (strcmp(token, "2>") == 0)
            cmd->error = strtok(NULL, " ");
        else
        {
            cmd->argv[i++] = token;
        }

        token = strtok(NULL, " ");
    }
    cmd->argv[i] = NULL;

    return;
}

int main()
{
    char *base = COMMAND_DIR;
    char buffer[BUFFER_SIZE];
    char *history[HISTORY_SIZE] = {NULL};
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
        int history_idx = history_count % HISTORY_SIZE;
        if (history[history_idx] != NULL)
        {
            free(history[history_idx]);
        }
        history[history_idx] = malloc(strlen(buffer) + 1);
        strcpy(history[history_idx], buffer);
        history_count++;

        char* commands[MAX_ARGS];
        split_pipe(buffer, commands);
        Command cmd = {0};

        char *arguments[MAX_ARGS];
        char *input_file = NULL, *output_file = NULL, *error_file = NULL;
        parse(buffer, &cmd);

        if (cmd.argv[0] == NULL)
            continue;
        if (strcmp(cmd.argv[0], "clear") == 0)
        {
            printf("\033[2J\033[H");
            fflush(stdout);
        }
        else if (strcmp(cmd.argv[0], "ls") == 0)
        {
            char path[PATH_SIZE];

            snprintf(
                path,
                sizeof(path),
                "%sls",
                base);

            run_command(path, &cmd);
        }
        else if (strcmp(cmd.argv[0], "pwd") == 0)
        {
            char path[PATH_SIZE];

            snprintf(
                path,
                sizeof(path),
                "%spwd",
                base);

            run_command(path, &cmd);
        }
        else if (strcmp(cmd.argv[0], "cd") == 0)
        {
            char *path;
            if (cmd.argv[1] == NULL)
                path = getenv("HOME");
            else
            {
                path = cmd.argv[1];
            }

            if (chdir(path) != 0)
            {
                perror("chdir");
            }
        }
        else if (strcmp(cmd.argv[0], "cat") == 0)
        {
            char path[PATH_SIZE];
            snprintf(path, sizeof(path), "%scat", base);
            run_command(path, &cmd);
        }
        else if (strcmp(cmd.argv[0], "touch") == 0)
        {
            char path[PATH_SIZE];
            snprintf(
                path,
                sizeof(path),
                "%stouch",
                base);
            run_command(path, &cmd);
        }
        else if (strcmp(cmd.argv[0], "history") == 0)
        {
            int l = history_count < HISTORY_SIZE ? history_count : HISTORY_SIZE;
            for (int i = 0; i < l; i++)
            {
                if (history[i])
                    printf("%d %s\n", i + 1, history[i]);
            }
        }
        else if (strcmp(cmd.argv[0], "mkdir") == 0)
        {
            char path[PATH_SIZE];
            snprintf(path, sizeof(path), "%smkdir", base);
            run_command(path, &cmd);
        }

    }
    return 0;
}