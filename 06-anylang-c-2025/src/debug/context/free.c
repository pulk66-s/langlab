#include "debug.h"
#include <stdlib.h>

void free_debug_context(debug_context_t *ctx)
{
    if (!ctx) {
        return;
    }

    free_grammar_context(ctx);
    free_token_context(ctx);
    free_debug_lists(ctx);
}
