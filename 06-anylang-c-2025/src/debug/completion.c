#include "debug.h"
#include <readline/readline.h>
#include <readline/history.h>
#include <string.h>
#include <stdlib.h>

static const char *COMMANDS[] = {
    "load_grammar", "show_grammar", "show_rule", "list_rules", "validate_grammar",
    "parse_file", "parse_string", "show_tokens", "token_at", "clear_tokens",
    "show_ast", "show_ast_node", "traverse_ast", "find_node", "ast_stats",
    "breakpoint", "bp", "step", "s", "continue", "c", "inspect", "watch", "backtrace", "bt",
    "help", "?", "clear", "cls", "history", "save_output", "load_file", "set", "reset",
    "exit", "quit", "q",
    NULL
};

char *command_generator(const char *text, int state)
{
    static int list_index;
    static size_t len;
    
    if (!state) {
        list_index = 0;
        len = strlen(text);
    }
    
    const char *name;
    while ((name = COMMANDS[list_index++])) {
        if (strncmp(name, text, len) == 0) {
            return strdup(name);
        }
    }
    
    return NULL;
}

char **command_completion(const char *text, int start, int end)
{
    (void)end;
    
    if (start == 0) {
        return rl_completion_matches(text, command_generator);
    }
    

    rl_attempted_completion_over = 0;
    return NULL;
}

void init_readline(void)
{
    rl_attempted_completion_function = command_completion;
    rl_readline_name = "debug";
    rl_completion_append_character = ' ';
}
