#include "debug.h"
#include "logger.h"
#include <stdio.h>

void print_debug_header(void)
{
    logger_t logger = get_logger();

    logger.info("==============================================");
    logger.info("  AST & Grammar Debug Terminal");
    logger.info("  Type 'help' for available commands");
    logger.info("  Use TAB for auto-completion");
    logger.info("  Type 'exit' to quit");
    logger.info("==============================================\n");
}
