#include "grammar.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int try_range(grammar_value_t **expr, char *str)
{
    int start = 0;
    int end = 0;
    char *tok = NULL;

    for (; is_space(*str); str++);
    if (*str != '[')
        return 0;
    tok = strtok(str + 1, "-");
    if (!tok)
        return 0;
    start = atoi(tok);
    tok = strtok(NULL, "]");
    if (!tok)
        return 0;
    end = atoi(tok);
    (*expr)->type = GRAMMAR_VALUE_TYPE_RANGE;
    (*expr)->value.range.start = start;
    (*expr)->value.range.end = end;
    return 1;
}

static int try_call(grammar_value_t **expr, char *str)
{
    int end = 0;
    int start = 0;

    for (; is_space(str[end]); end++);
    start = end;
    for (; is_alpha(str[end]); end++);
    (*expr)->type = GRAMMAR_VALUE_TYPE_CALL;
    (*expr)->value.call_name = malloc((end - start + 1) * sizeof(char));
    if (!(*expr)->value.call_name)
        return 0;
    memset((*expr)->value.call_name, 0, (end - start + 1) * sizeof(char));
    strncpy((*expr)->value.call_name, str + start, end - start);
    return 1;
}

static int try_array(grammar_value_t **expr, char *str)
{
    char *sub_expr;

    for (int i = 0; !is_space(str[i]); i++) {
        if (str[i] == DEFAULT_ONE_OR_MORE_SYMBOL) {
            sub_expr = strndup(str, i);
            if (!sub_expr)
                return 0;
            (*expr)->type = GRAMMAR_VALUE_TYPE_ONE_OR_MORE;
            (*expr)->value.one_or_more = parse_value_from_str(sub_expr);
            free(sub_expr);
            return 1;
        }
    }
    return 0;
}

grammar_value_t *parse_value_from_str(char *str)
{
    grammar_value_t *value = malloc(sizeof(grammar_value_t));

    if (!value)
        return NULL;
    memset(value, 0, sizeof(grammar_value_t));
    if (try_array(&value, str))
        return value;
    if (try_range(&value, str))
        return value;
    if (try_call(&value, str))
        return value;
    return NULL;
}

void delete_grammar_value(grammar_value_t *value)
{
    if (!value)
        return;
    if (value->type == GRAMMAR_VALUE_TYPE_CALL) {
        free(value->value.call_name);
    }
    free(value);
}
