#include "debug.h"
#include "linked_list.h"
#include "token.h"
#include <stdlib.h>

void free_token_context(debug_context_t *ctx)
{
    if (ctx->current_tokens) {
        free_ll((LINKED_LIST(void) *)ctx->current_tokens, (free_data_func_t)free_token_atom);
    }
    if (ctx->current_source) {
        free(ctx->current_source);
    }
}
