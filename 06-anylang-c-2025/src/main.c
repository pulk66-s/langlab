#include "flags.h"
#include "logger.h"
#include "grammar.h"
#include <stdlib.h>

static int start_compilation(flags_t flags)
{
    grammar_t *grammar = parse_grammar(NULL);

    if (!grammar)
        return EXIT_FAILURE;
    free_grammar(grammar);
    return EXIT_SUCCESS;
}

int main(int ac, char **av)
{
    flags_t flags = get_flags(ac, av);
    logger_t logger;

    logger = get_logger();
    if (flags.verbose)
        logger.set_verbose_mode(1);
    if (flags.help)
        print_help();
    return start_compilation(flags);
}
