#include "debug.h"
#include "logger.h"
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>

static void process_input(debug_context_t *ctx, char *input)
{
    add_to_debug_history(ctx, input);
    command_handler(input, ctx);
}

static char *read_user_input(void)
{
    char *input = readline("debug> ");
    if (!input) {
        printf("\n");
    }
    return input;
}

static void run_debug_loop(debug_context_t *ctx)
{
    char *input;

    while (ctx->running) {
        input = read_user_input();
        if (!input) {
            break;
        }

        if (*input) {
            process_input(ctx, input);
        }

        free(input);
    }
}

int main(void)
{
    logger_t logger = get_logger();
    debug_context_t debug_ctx = {0};

    create_debug_context(&debug_ctx);
    init_commands();
    init_readline();
    print_debug_header();
    run_debug_loop(&debug_ctx);
    free_debug_context(&debug_ctx);
    logger.info("Debug session ended.");
    return 0;
}
