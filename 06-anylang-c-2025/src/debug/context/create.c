#include "debug.h"
#include "linked_list.h"
#include <stdlib.h>

void create_debug_context(debug_context_t *ctx)
{
    if (!ctx) {
        return;
    }

    ctx->running = true;
    ctx->current_grammar = NULL;
    ctx->current_grammar_file = NULL;
    ctx->current_tokens = NULL;
    ctx->current_source = NULL;
    ctx->breakpoints = create_ll();
    ctx->watch_list = NULL;
    ctx->history = NULL;
    ctx->history_index = 0;
    ctx->current_token_index = 0;
    ctx->step_mode = false;
}
