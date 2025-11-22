#include "grammar.h"
#include "dict.h"
#include "logger.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char *load_file(const char *path)
{
    FILE *file = fopen(path, "r");
    char *buffer;
    long length;

    if (!file)
        return NULL;
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fseek(file, 0, SEEK_SET);
    buffer = malloc(length + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }
    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    fclose(file);
    return buffer;
}

static int add_str_expr_to_grammar(grammar_t *grammar, char *str_expr)
{
    logger_t logger = get_logger();
    char *tok = strtok(str_expr, "=");
    char *name = tok;
    char *expr = strtok(NULL, "=");
    grammar_value_t *value;

    for (; is_space(*name); name++);
    for (; is_space(*expr); expr++);
    name = strtok(name, " ");
    expr = strtok(expr, " ");
    value = parse_value_from_str(expr);
    if (!value) {
        logger.error("Failed to parse grammar value from string: %s", expr);
        return 0;
    }
    print_grammar_value(value);
    return dict_set((DICT(void) **)&grammar->exprs, name, value);
}

static int set_grammar_from_string(grammar_t *grammar, char *grammar_str)
{
    logger_t logger = get_logger();
    char **all_str_exprs = get_all_str_exprs(grammar_str);

    if (!all_str_exprs) {
        logger.error("Failed to extract string expressions from grammar.");
        return 0;
    }
    for (size_t i = 0; all_str_exprs[i]; i++) {
        if (!add_str_expr_to_grammar(grammar, all_str_exprs[i])) {
            logger.error("Failed to add string expression to grammar: %s", all_str_exprs[i]);
            for (size_t j = 0; all_str_exprs[j]; j++)
                free(all_str_exprs[j]);
            free(all_str_exprs);
            return 0;
        }
    }
    for (size_t i = 0; all_str_exprs[i]; i++)
        free(all_str_exprs[i]);
    free(all_str_exprs);
    return 1;
}

grammar_t *parse_grammar(const char *grammar_path)
{
    grammar_t *grammar = malloc(sizeof(grammar_t));
    char *grammar_content;

    if (!grammar)
        return NULL;
    memset(grammar, 0, sizeof(grammar_t));
    grammar->exprs = (DICT(grammar_value_t) *)new_dict();
    grammar_path = grammar_path ? grammar_path : DEFAULT_GRAMMAR_FILE;
    grammar_content = load_file(grammar_path);
    if (!grammar_content) {
        delete_dict((DICT(void) *)grammar->exprs, (free_value_func_t)delete_grammar_value);
        free(grammar);
        return NULL;
    }
    if (!set_grammar_from_string(grammar, grammar_content)) {
        free(grammar_content);
        delete_dict((DICT(void) *)grammar->exprs, (free_value_func_t)delete_grammar_value);
        free(grammar);
        return NULL;
    }
    free(grammar_content);
    return grammar;
}

void free_grammar(grammar_t *grammar)
{
    if (!grammar)
        return;
    if (grammar->exprs)
        delete_dict((DICT(void) *)grammar->exprs, (free_value_func_t)delete_grammar_value);
    free(grammar);
}
