#include "grammar.h"
#include "logger.h"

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
        default:
            logger.info("Unknown grammar value type.");
            break;
    }
}
