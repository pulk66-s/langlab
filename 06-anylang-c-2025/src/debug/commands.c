#include "debug.h"
#include "dict.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static DICT(debug_command) *commands;
static bool initialized = false;

void exit_command_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    ctx->running = false;
}

void init_commands(void)
{
    if (initialized)
        return;

    commands = (DICT(debug_command) *)new_dict();
    debug_command_t *exit_cmd = malloc(sizeof(debug_command_t));
    exit_cmd->handler = exit_command_handler;
    dict_set((DICT(void) **)&commands, "exit", exit_cmd);
    initialized = true;
}

static char *get_command_name(const char *input)
{
    static char name[256];

    sscanf(input, "%s", name);
    return name;
}

static int arg_size(const char *input)
{
    int size = 0;
    const char *ptr = input;

    while (*ptr) {
        while (*ptr && *ptr == ' ')
            ptr++;
        if (*ptr && *ptr != ' ')
            size++;
        while (*ptr && *ptr != ' ')
            ptr++;
    }
    return size - 1; // Exclude command name
}

static char **get_command_args(const char *input)
{
    int size = arg_size(input);
    char **args = malloc(sizeof(char *) * (size + 1));
    char *token = strtok((char *)input, " ");
    size_t token_len = 0;

    memset(args, 0, sizeof(char *) * (size + 1));
    if (!args)
        return NULL;
    token = strtok(NULL, " "); // Skip command name
    for (int i = 0; i < size; i++) {
        if (!token)
            break;
        token_len = strlen(token);
        args[i] = malloc(sizeof(char) * (token_len + 1));
        memset(args[i], 0, token_len + 1);
        strncpy(args[i], token, token_len);
        token = strtok(NULL, " ");
    }
    return args;
}

void command_handler(const char *input, debug_context_t *ctx)
{
    char *name = get_command_name(input);
    char **args = get_command_args(input);
    debug_command_t *res = dict_get((DICT(void) *)commands, name);

    printf("Command received: (%s)\n", name);
    for (int i = 0; args[i] != NULL; i++) {
        printf("  Arg[%d]: %s\n", i, args[i]);
    }
    if (!res) {
        printf("Unknown command: (%s)", input);
        for (int i = 0; args[i] != NULL; i++)
            free(args[i]);
        free(args);
        return;
    }
    printf("handling command: %s\n", name);
    res->handler(args, ctx);
    for (int i = 0; args[i] != NULL; i++)
        free(args[i]);
    free(args);
}
