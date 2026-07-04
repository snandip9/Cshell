#define _GNU_SOURCE
#define MAX_BUFFER 1024
#define MAX_ARGS 64
#define SEPARATORS " \t\n"

#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include "internal.h"
#include "external.h"

char prompt[MAX_BUFFER];
char cwd[MAX_BUFFER];

void perform_commands(FILE *input)
{
    char buf[MAX_BUFFER];
    char *args[MAX_ARGS];
    char **arg;

    while (1)
    {
      
        if (input == stdin)
        {
            if (getcwd(cwd, sizeof(cwd)) != NULL)
                snprintf(prompt, sizeof(prompt), "%s> ", cwd);
            else
                snprintf(prompt, sizeof(prompt), "myshell> ");

            fputs(prompt, stdout);
            fflush(stdout);
        }

        if (fgets(buf, MAX_BUFFER, input) == NULL)
            break;

        arg = args;
        *arg++ = strtok(buf, SEPARATORS);

        while ((*arg++ = strtok(NULL, SEPARATORS)));

        if (args[0] == NULL)
            continue;

        if (!strcmp(args[0], "clear"))
            internalclr(args);

        else if (!strcmp(args[0], "quit"))
            return;

        else if (!strcmp(args[0], "pause"))
            internalpause(args);

        else if (!strcmp(args[0], "dir"))
            internaldir(args);

        else if (!strcmp(args[0], "environ"))
            internalenviron(args);

        else if (!strcmp(args[0], "echo"))
            internalecho(args);

        else if (!strcmp(args[0], "cd"))
            internalcd(args);

        else
            execute_command(args);
    }
}

int main(int argc, char **argv)
{
    if (argc == 1)
    {
        perform_commands(stdin);
    }

    else if (argc == 2)
    {
        FILE *file = fopen(argv[1], "r");

        if (file == NULL)
        {
            perror("Failed to open file");
            return 1;
        }

        perform_commands(file);

        fclose(file);
    }

    else
    {
        fprintf(stderr, "Usage: %s [batchfile]\n", argv[0]);
        return 1;
    }

    return 0;
}