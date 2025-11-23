#include "flags.h"
#include "logger.h"
#include "grammar.h"
#include "result.h"
#include "token.h"
#include <stdlib.h>
#include <stdio.h>

static int start_compilation(flags_t flags)
{
    grammar_t *grammar = parse_grammar(NULL);
    RESULT(token_parse_result) res;
    logger_t logger = get_logger();

    if (!grammar)
        return EXIT_FAILURE;
    print_grammar(grammar);
    for (int i = 0; flags.input_files[i] != NULL; i++) {
        logger.dev("Parsing tokens from file: %s", flags.input_files[i]);
        res = parse_tokens_from_file(grammar, flags.input_files[i]);
        if (res.ok) {
            print_tokens_list(res.value.ok_value);
        } else {
            logger.error("Failed to parse tokens from file '%s': %s", flags.input_files[i], res.value.err_value);
        }
    }
    printf("-----\n");
    free_grammar(grammar);
    return EXIT_SUCCESS;
}

int main(int ac, char **av)
{
    flags_t flags = get_flags(ac, av);
    logger_t logger;

    logger = get_logger();
    if (!has_input_files(flags)) {
        logger.error("No input files provided.");
        print_help();
        return EXIT_FAILURE;
    }
    if (flags.verbose)
        logger.set_verbose_mode(1);
    if (flags.help)
        print_help();
    int result = start_compilation(flags);
    free_flags(flags);
    return result;
}
