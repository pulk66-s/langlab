#include "grammar.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>

void print_grammar_value(grammar_value_t *value)
{
    logger_t logger = get_logger();

    if (!value)
        return;
    switch (value->type) {
        case GRAMMAR_VALUE_TYPE_RANGE:
            logger.info("Range: ([%d-%d])", value->value.range.start, value->value.range.end);
            break;
        case GRAMMAR_VALUE_TYPE_CALL:
            logger.info("Call: (%s)", value->value.call_name);
            break;
        case GRAMMAR_VALUE_TYPE_ONE_OR_MORE:
            logger.info("One or more of:");
            print_grammar_value(value->value.one_or_more);
            break;
        default:
            logger.info("Unknown grammar value type.");
            break;
    }
}

static void print_key(const char *key, grammar_value_t *value)
{
    logger_t logger = get_logger();

    logger.info("key: %s -> value: ", key);
    print_grammar_value(value);
}

void print_grammar(grammar_t *grammar)
{
    logger_t logger = get_logger();

    logger.info("Grammar Expressions:");
    foreach_dict((DICT(void) *)grammar->exprs, (foreach_dict_func_t)print_key);
}
