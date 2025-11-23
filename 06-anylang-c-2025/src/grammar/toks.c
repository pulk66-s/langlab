#include "logger.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int is_space(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

int is_alpha(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static size_t count_str_exprs(char *str)
{
    size_t count = 0;

    for (int i = 0; str[i]; i++) {
        if (str[i] == ';')
            count++;
    }
    return count;
}

char **get_all_str_exprs(char *str)
{
    size_t len = strlen(str);

    for (size_t i = len - 1; is_space(str[i]); i--)
        str[i] = '\0';

    size_t nb_exprs = count_str_exprs(str);
    char **exprs = malloc((nb_exprs + 1) * sizeof(char *));
    char *tok = strtok(str, ";");
    size_t index = 0;

    if (!exprs)
        return NULL;
    memset(exprs, 0, (nb_exprs + 1) * sizeof(char *));
    while (tok) {
        exprs[index] = malloc((strlen(tok) + 1) * sizeof(char));
        if (!exprs[index]) {
            for (size_t j = 0; j < index; j++)
                free(exprs[j]);
            free(exprs);
            return NULL;
        }
        strcpy(exprs[index], tok);
        index++;
        tok = strtok(NULL, ";");
    }
    exprs[index] = NULL;
    return exprs;
}
