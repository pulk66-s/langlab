#include "debug.h"
#include "linked_list.h"
#include <readline/history.h>
#include <string.h>
#include <stdlib.h>

static char *strip_trailing_newline(const char *cmd)
{
    if (!cmd) {
        return NULL;
    }

    size_t len = strlen(cmd);
    char *cmd_copy = strndup(cmd, len);
    if (!cmd_copy) {
        return NULL;
    }

    if (len > 0 && cmd_copy[len - 1] == '\n') {
        cmd_copy[len - 1] = '\0';
    }

    return cmd_copy;
}

static LINKED_LIST(string) *create_history_item(char *cmd_copy)
{
    LINKED_LIST(string) *hist_item = malloc(sizeof(LINKED_LIST(string)));
    if (!hist_item) {
        return NULL;
    }

    hist_item->data = cmd_copy;
    hist_item->next = NULL;
    return hist_item;
}

void add_to_debug_history(debug_context_t *ctx, const char *cmd)
{
    if (!ctx || !cmd || !*cmd) {
        return;
    }


    add_history(cmd);


    char *cmd_copy = strip_trailing_newline(cmd);
    if (!cmd_copy || !*cmd_copy) {
        free(cmd_copy);
        return;
    }


    LINKED_LIST(string) *hist_item = create_history_item(cmd_copy);
    if (!hist_item) {
        free(cmd_copy);
        return;
    }

    append_ll((LINKED_LIST(void) **)&ctx->history, (void *)hist_item);
    ctx->history_index++;
}
