#include "debug.h"
#include "grammar.h"
#include <stdlib.h>

void free_grammar_context(debug_context_t *ctx)
{
    if (ctx->current_grammar) {
        free_grammar(ctx->current_grammar);
    }
    if (ctx->current_grammar_file) {
        free(ctx->current_grammar_file);
    }
}
