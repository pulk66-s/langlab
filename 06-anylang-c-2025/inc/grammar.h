#ifndef __GRAMMAR_H__
    #define __GRAMMAR_H__

    #include "dict.h"
    #define DEFAULT_GRAMMAR_FILE "grammar/holyc.grammar"
    #define GRAMMAR_ENTRY_POINT "program"

typedef enum grammar_value_type_e {
    GRAMMAR_VALUE_TYPE_RANGE,
    GRAMMAR_VALUE_TYPE_CALL
} grammar_value_type_t;

typedef struct range_s {
    int start;
    int end;
} range_t;

typedef struct grammar_value_s {
    grammar_value_type_t type;
    union {
        range_t range;
        char *call_name;
    } value;
} grammar_value_t;

DECL_DICT(grammar_value_t, grammar_value_t);

typedef struct grammar_s {
    DICT(grammar_value_t) *exprs;
} grammar_t;

grammar_t *parse_grammar(const char *grammar_file);
grammar_value_t *parse_value_from_str(char *str);
void free_grammar(grammar_t *grammar);
char **get_all_str_exprs(char *str);
int is_space(char c);
void print_grammar_value(grammar_value_t *value);
void delete_grammar_value(grammar_value_t *value);
char *load_file(const char *path);

#endif
