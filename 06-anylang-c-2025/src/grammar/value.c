#include "grammar.h"
#include <stdlib.h>
#include <string.h>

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
    size_t len = strlen(str);

    for (; is_space(*str); str++);
    for (size_t i = len - 1; is_space(str[i]); i--)
        str[i] = '\0';
    (*expr)->type = GRAMMAR_VALUE_TYPE_CALL;
    (*expr)->value.call_name = malloc((strlen(str) + 1) * sizeof(char));
    if (!(*expr)->value.call_name)
        return 0;
    memset((*expr)->value.call_name, 0, (strlen(str) + 1) * sizeof(char));
    strcpy((*expr)->value.call_name, str);
    return 1;
}

grammar_value_t *parse_value_from_str(char *str)
{
    grammar_value_t *value = malloc(sizeof(grammar_value_t));

    if (!value)
        return NULL;
    memset(value, 0, sizeof(grammar_value_t));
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
