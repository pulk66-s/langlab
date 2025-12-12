#include "debug.h"
#include "linked_list.h"
#include <stdlib.h>

void free_debug_lists(debug_context_t *ctx)
{
    if (ctx->breakpoints) {
        free_ll(ctx->breakpoints, free);
    }
    if (ctx->watch_list) {
        free_ll((LINKED_LIST(void) *)ctx->watch_list, free);
    }
    if (ctx->history) {
        free_ll((LINKED_LIST(void) *)ctx->history, free);
    }
}
