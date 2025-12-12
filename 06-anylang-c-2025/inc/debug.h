#ifndef __DEBUG_H__
#define __DEBUG_H__

#include "dict.h"
#include "grammar.h"
#include "token.h"
#include "linked_list.h"
#include <stdbool.h>


typedef struct debug_context_s {
    bool running;
    grammar_t *current_grammar;
    char *current_grammar_file;
    LINKED_LIST(token_atom_t) *current_tokens;
    char *current_source;

    LINKED_LIST(void) *breakpoints;

    LINKED_LIST(string) *watch_list;

    LINKED_LIST(string) *history;
    int history_index;

    int current_token_index;
    bool step_mode;
} debug_context_t;

typedef struct debug_command_s {
    void (*handler)(char **args, debug_context_t *ctx);
    const char *help_text;
    const char *usage;
} debug_command_t;

DECL_DICT(debug_command_t, debug_command);


void load_grammar_handler(char **args, debug_context_t *ctx);
void show_grammar_handler(char **args, debug_context_t *ctx);
void show_rule_handler(char **args, debug_context_t *ctx);
void validate_grammar_handler(char **args, debug_context_t *ctx);
void list_rules_handler(char **args, debug_context_t *ctx);


void parse_file_handler(char **args, debug_context_t *ctx);
void parse_string_handler(char **args, debug_context_t *ctx);
void show_tokens_handler(char **args, debug_context_t *ctx);
void clear_tokens_handler(char **args, debug_context_t *ctx);
void token_at_handler(char **args, debug_context_t *ctx);


void show_ast_handler(char **args, debug_context_t *ctx);
void show_ast_node_handler(char **args, debug_context_t *ctx);
void traverse_ast_handler(char **args, debug_context_t *ctx);
void find_node_handler(char **args, debug_context_t *ctx);
void ast_stats_handler(char **args, debug_context_t *ctx);


void breakpoint_handler(char **args, debug_context_t *ctx);
void step_handler(char **args, debug_context_t *ctx);
void continue_handler(char **args, debug_context_t *ctx);
void inspect_handler(char **args, debug_context_t *ctx);
void watch_handler(char **args, debug_context_t *ctx);
void backtrace_handler(char **args, debug_context_t *ctx);


void help_handler(char **args, debug_context_t *ctx);
void clear_handler(char **args, debug_context_t *ctx);
void history_handler(char **args, debug_context_t *ctx);
void save_output_handler(char **args, debug_context_t *ctx);
void load_file_handler(char **args, debug_context_t *ctx);
void set_handler(char **args, debug_context_t *ctx);
void reset_handler(char **args, debug_context_t *ctx);
void exit_command_handler(char **args, debug_context_t *ctx);


void init_commands(void);
void command_handler(const char *input, debug_context_t *ctx);


void create_debug_context(debug_context_t *ctx);
void free_debug_context(debug_context_t *ctx);
void free_grammar_context(debug_context_t *ctx);
void free_token_context(debug_context_t *ctx);
void free_debug_lists(debug_context_t *ctx);


char *command_generator(const char *text, int state);
char **command_completion(const char *text, int start, int end);
void init_readline(void);


void add_to_debug_history(debug_context_t *ctx, const char *cmd);


void print_debug_header(void);

#endif
