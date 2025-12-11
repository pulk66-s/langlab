#ifndef __DEBUG_H__
#define __DEBUG_H__

#include "dict.h"
#include <stdbool.h>

typedef struct debug_context_s {
    bool running;
} debug_context_t;

typedef struct debug_command_s {
    void (*handler)(char **args, debug_context_t *ctx);
} debug_command_t;

DECL_DICT(debug_command_t, debug_command);

void exit_command_handler(char **args, debug_context_t *ctx);
void init_commands(void);
void command_handler(const char *input, debug_context_t *ctx);

#endif
