#ifndef __TOKEN_H__
    #define __TOKEN_H__

    #include "linked_list.h"
    #include "grammar.h"
    #include "result.h"

typedef struct token_atom_s {
    enum {
        TOKEN_ATOM_TYPE_STR,
        TOKEN_ATOM_TYPE_INT
    } type;
    union {
        char *str_value;
        int int_value;
    } value;
} token_atom_t;

DECL_LL(token_atom_t, token_atom_t);
DECL_RESULT(LINKED_LIST(token_atom_t) *, char *, token_parse_result);

RESULT(token_parse_result) parse_tokens_from_file(grammar_t *grammar, const char *file_path);
RESULT(token_parse_result) parse_tokens(grammar_t *grammar, const char *input);
void print_token_atom(token_atom_t *atom);
void print_tokens_list(LINKED_LIST(token_atom_t) *tokens);
void free_token_atom(token_atom_t *atom);

#endif
