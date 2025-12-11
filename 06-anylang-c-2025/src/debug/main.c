#include "logger.h"
#include <stdio.h>
#include <string.h>
#include "debug.h"

int main(void)
{
    logger_t logger = get_logger();
    char input[256] = {0};
    debug_context_t debug_ctx = { .running = true };

    init_commands();
    while (debug_ctx.running) {
        printf("debug> ");
        if (fgets(input, sizeof(input), stdin) == NULL)
            break;
        command_handler(input, &debug_ctx);
    }
    return 0;
}
