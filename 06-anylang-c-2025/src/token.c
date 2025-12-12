#include "token.h"
#include "result.h"
#include "dict.h"
#include "grammar.h"
#include "logger.h"
#include "linked_list.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static RESULT(token_parse_result) parse_tokens_from_value(grammar_t *grammar, grammar_value_t *expr, const char *input);

static RESULT(token_parse_result) parse_call_grammar_value(grammar_t *grammar, const char *call_name, const char *input)
{
    grammar_value_t *called_expr = dict_get((DICT(void) *)grammar->exprs, call_name);
    logger_t logger = get_logger();

    if (!called_expr) {
        logger.error("Called grammar expression '%s' not found.", call_name);
        return ERR(token_parse_result, "Called grammar expression not found");
    }
    return parse_tokens_from_value(grammar, called_expr, input);
}

static RESULT(token_parse_result) parse_range_grammar_value(grammar_t *grammar, range_t range, const char *input)
{
    logger_t logger = get_logger();
    LINKED_LIST(token_atom_t) *tokens = (LINKED_LIST(token_atom_t) *)create_ll();
    int r = input[0] - '0';
    token_atom_t *atom;

    if (r < range.start || r > range.end) {
        logger.dev("Input '%c' not in range [%d-%d].", input[0], range.start, range.end);
        return ERR(token_parse_result, "Input not in range");
    }
    atom = malloc(sizeof(token_atom_t));
    if (!atom)
        return ERR(token_parse_result, "Memory allocation failed");
    atom->type = TOKEN_ATOM_TYPE_INT;
    atom->value.int_value = r;
    append_ll((LINKED_LIST(void) **)&tokens, (LINKED_LIST(void) *)atom);
    return OK(token_parse_result, tokens);
}

static RESULT(token_parse_result) parse_one_or_more_grammar_value(grammar_t *grammar, grammar_value_t *inner_expr, const char *input)
{
    logger_t logger = get_logger();
    LINKED_LIST(token_atom_t) *tokens = (LINKED_LIST(token_atom_t) *)create_ll();
    RESULT(token_parse_result) res;
    size_t offset = 0;

    while (input[offset] != '\0') {
        res = parse_tokens_from_value(grammar, inner_expr, &input[offset]);
        if (!res.ok) {
            break;
        }
        merge_ll((LINKED_LIST(void) **)&tokens, (LINKED_LIST(void) *)res.value.ok_value);
        offset++;
    }
    if (ll_size((LINKED_LIST(void) *)tokens) == 0) {
        logger.dev("No tokens parsed for one_or_more grammar value.");
        return ERR(token_parse_result, "No tokens parsed for one_or_more grammar value");
    }
    return OK(token_parse_result, tokens);
}

static RESULT(token_parse_result) parse_tokens_from_value(grammar_t *grammar, grammar_value_t *expr, const char *input)
{
    logger_t logger = get_logger();
    LINKED_LIST(token_atom_t) *tokens = (LINKED_LIST(token_atom_t) *)create_ll();

    switch (expr->type) {
        case GRAMMAR_VALUE_TYPE_CALL:
            return parse_call_grammar_value(grammar, expr->value.call_name, input);
        case GRAMMAR_VALUE_TYPE_RANGE:
            return parse_range_grammar_value(grammar, expr->value.range, input);
        case GRAMMAR_VALUE_TYPE_ONE_OR_MORE:
            return parse_one_or_more_grammar_value(grammar, expr->value.one_or_more, input);
        default:
            logger.error("Unsupported grammar value type %d for token parsing.", expr->type);
            return ERR(token_parse_result, "Unsupported grammar value type for token parsing");
    }
}

RESULT(token_parse_result) parse_tokens(grammar_t *grammar, const char *input)
{
    LINKED_LIST(token_atom_t) *tokens = (LINKED_LIST(token_atom_t) *)create_ll();
    grammar_value_t *expr = dict_get((DICT(void) *)grammar->exprs, GRAMMAR_ENTRY_POINT);
    RESULT(token_parse_result) res;

    if (!expr)
        return ERR(token_parse_result, "Grammar entry point not found");
    print_grammar_value(expr);
    res = parse_tokens_from_value(grammar, expr, input);
    if (!res.ok) {
        free_ll((LINKED_LIST(void) *)tokens, (free_data_func_t)free_token_atom);
        return res;
    }
    merge_ll((LINKED_LIST(void) **)&tokens, (LINKED_LIST(void) *)res.value.ok_value);
    return OK(token_parse_result, tokens);
}

RESULT(token_parse_result) parse_tokens_from_file(grammar_t *grammar, const char *file_path)
{
    char *buff = load_file(file_path);

    if (!buff)
        return ERR(token_parse_result, "Failed to load file");
    return parse_tokens(grammar, buff);
}

void print_token_atom(token_atom_t *atom)
{
    logger_t logger = get_logger();

    if (!atom)
        return;
    switch (atom->type) {
        case TOKEN_ATOM_TYPE_STR:
            logger.dev("Token Atom (String): %s", atom->value.str_value);
            break;
        case TOKEN_ATOM_TYPE_INT:
            logger.dev("Token Atom (Integer): %d", atom->value.int_value);
            break;
        default:
            logger.dev("Token Atom: Unknown type");
            break;
    }
}

void print_tokens_list(LINKED_LIST(token_atom_t) *tokens)
{
    foreach_ll((LINKED_LIST(void) *)tokens, (foreach_data_func_t)print_token_atom);
}

void free_token_atom(token_atom_t *atom)
{
    if (!atom)
        return;
    if (atom->type == TOKEN_ATOM_TYPE_STR) {
        free(atom->value.str_value);
    }
    free(atom);
}
