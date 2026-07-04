#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

void execute_command(char **args)
{
    pid_t pid;
    int background = 0;

    char *input_file = NULL;
    char *output_file = NULL;
    int append = 0;

    if (args[0] == NULL)
        return;

    for (int i = 0; args[i] != NULL; i++)
    {
        if (strcmp(args[i], "&") == 0)
        {
            background = 1;
            args[i] = NULL;
            break;
        }
    }

    for (int i = 0; args[i] != NULL; i++)
    {
        if (strcmp(args[i], "<") == 0)
        {
            input_file = args[i + 1];
            args[i] = NULL;
        }
        else if (strcmp(args[i], ">") == 0)
        {
            output_file = args[i + 1];
            append = 0;
            args[i] = NULL;
        }
        else if (strcmp(args[i], ">>") == 0)
        {
            output_file = args[i + 1];
            append = 1;
            args[i] = NULL;
        }
    }

    pid = fork();

    if (pid < 0)
    {
        perror("fork failed");
        return;
    }

    if (pid == 0)
    {
        // input redirection
        if (input_file)
        {
            int fd = open(input_file, O_RDONLY);
            if (fd < 0)
            {
                perror("input open");
                exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        // output redirection
        if (output_file)
        {
            int fd;

            if (append)
                fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
            else
                fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

            if (fd < 0)
            {
                perror("output open");
                exit(1);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        execvp(args[0], args);

        perror("execvp failed");
        exit(1);
    }

    else
    {
        if (!background)
            waitpid(pid, NULL, 0);
    }
}