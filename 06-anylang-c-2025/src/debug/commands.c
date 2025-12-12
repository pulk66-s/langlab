#include "debug.h"
#include "dict.h"
#include "logger.h"
#include "grammar.h"
#include "token.h"
#include "result.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static DICT(debug_command) *commands;
static bool initialized = false;

void load_grammar_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: load_grammar <grammar_file>");
        return;
    }
    
    logger.info("Attempting to load grammar from: %s", args[0]);
    
    if (ctx->current_grammar) {
        free_grammar(ctx->current_grammar);
        ctx->current_grammar = NULL;
    }
    if (ctx->current_grammar_file) {
        free(ctx->current_grammar_file);
        ctx->current_grammar_file = NULL;
    }
    

    FILE *test = fopen(args[0], "r");
    if (!test) {
        logger.error("Cannot open file: %s", args[0]);
        return;
    }
    fclose(test);
    
    ctx->current_grammar = parse_grammar(args[0]);
    if (ctx->current_grammar) {
        ctx->current_grammar_file = strdup(args[0]);
        logger.info("Grammar loaded successfully from: %s", args[0]);
    } else {
        logger.error("Failed to parse grammar from: %s", args[0]);
    }
}

void show_grammar_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_grammar) {
        logger.error("No grammar loaded. Use 'load_grammar <file>' first.");
        return;
    }
    
    logger.info("=== Current Grammar ===");
    logger.info("File: %s", ctx->current_grammar_file ? ctx->current_grammar_file : "N/A");
    print_grammar(ctx->current_grammar);
}

void show_rule_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: show_rule <rule_name>");
        return;
    }
    
    if (!ctx->current_grammar) {
        logger.error("No grammar loaded. Use 'load_grammar <file>' first.");
        return;
    }
    
    grammar_value_t *rule = dict_get((DICT(void) *)ctx->current_grammar->exprs, args[0]);
    if (!rule) {
        logger.error("Rule '%s' not found in grammar.", args[0]);
        return;
    }
    
    logger.info("Rule: %s", args[0]);
    print_grammar_value(rule);
}

void validate_grammar_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_grammar) {
        logger.error("No grammar loaded. Use 'load_grammar <file>' first.");
        return;
    }
    
    logger.info("Validating grammar...");
    logger.info("Grammar validation not yet implemented.");
}

static void print_rule_name(const char *key, __attribute__((unused)) grammar_value_t *value)
{
    logger_t logger = get_logger();
    logger.info("  - %s", key);
}

void list_rules_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_grammar) {
        logger.error("No grammar loaded. Use 'load_grammar <file>' first.");
        return;
    }
    
    logger.info("Available rules:");
    foreach_dict((DICT(void) *)ctx->current_grammar->exprs, (foreach_dict_func_t)print_rule_name);
}

void parse_file_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: parse_file <source_file>");
        return;
    }
    
    if (!ctx->current_grammar) {
        logger.error("No grammar loaded. Use 'load_grammar <file>' first.");
        return;
    }
    
    if (ctx->current_tokens) {
        free_ll((LINKED_LIST(void) *)ctx->current_tokens, (free_data_func_t)free_token_atom);
        ctx->current_tokens = NULL;
    }
    if (ctx->current_source) {
        free(ctx->current_source);
        ctx->current_source = NULL;
    }
    
    logger.info("Parsing file: %s", args[0]);
    RESULT(token_parse_result) result = parse_tokens_from_file(ctx->current_grammar, args[0]);
    
    if (IS_OK(result)) {
        ctx->current_tokens = UNWRAP(result);
        ctx->current_source = strdup(args[0]);
        ctx->current_token_index = 0;
        size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
        logger.info("Successfully parsed %zu tokens from %s", token_count, args[0]);
    } else {
        logger.error("Parse failed: %s", UNWRAP_ERR(result));
    }
}

void parse_string_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: parse_string <string>");
        return;
    }
    
    if (!ctx->current_grammar) {
        logger.error("No grammar loaded. Use 'load_grammar <file>' first.");
        return;
    }
    
    if (ctx->current_tokens) {
        free_ll((LINKED_LIST(void) *)ctx->current_tokens, (free_data_func_t)free_token_atom);
        ctx->current_tokens = NULL;
    }
    if (ctx->current_source) {
        free(ctx->current_source);
        ctx->current_source = NULL;
    }
    
    logger.info("Parsing string: %s", args[0]);
    RESULT(token_parse_result) result = parse_tokens(ctx->current_grammar, args[0]);
    
    if (IS_OK(result)) {
        ctx->current_tokens = UNWRAP(result);
        ctx->current_source = strdup("<string>");
        ctx->current_token_index = 0;
        size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
        logger.info("Successfully parsed %zu tokens", token_count);
    } else {
        logger.error("Parse failed: %s", UNWRAP_ERR(result));
    }
}

void show_tokens_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No tokens available. Use 'parse_file' or 'parse_string' first.");
        return;
    }
    
    size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
    logger.info("=== Token List (%zu tokens) ===", token_count);
    logger.info("Source: %s", ctx->current_source ? ctx->current_source : "N/A");
    print_tokens_list(ctx->current_tokens);
}

void clear_tokens_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (ctx->current_tokens) {
        free_ll((LINKED_LIST(void) *)ctx->current_tokens, (free_data_func_t)free_token_atom);
        ctx->current_tokens = NULL;
    }
    if (ctx->current_source) {
        free(ctx->current_source);
        ctx->current_source = NULL;
    }
    ctx->current_token_index = 0;
    logger.info("Tokens cleared.");
}

void token_at_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: token_at <index>");
        return;
    }
    
    if (!ctx->current_tokens) {
        logger.error("No tokens available. Use 'parse_file' or 'parse_string' first.");
        return;
    }
    
    int index = atoi(args[0]);
    size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
    
    if (index < 0 || (size_t)index >= token_count) {
        logger.error("Index %d out of range (0-%zu)", index, token_count - 1);
        return;
    }
    
    LINKED_LIST(token_atom_t) *current = ctx->current_tokens;
    for (int i = 0; i < index && current; i++) {
        current = current->next;
    }
    
    if (current) {
        logger.info("Token[%d]: ", index);
        print_token_atom(&current->data);
    }
}

void show_ast_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No AST available. Parse a file first.");
        return;
    }
    
    logger.info("=== Abstract Syntax Tree ===");
    logger.info("Source: %s", ctx->current_source ? ctx->current_source : "N/A");
    logger.info("Full AST visualization not yet implemented.");
    logger.info("Use 'show_tokens' to see parsed tokens.");
}

void show_ast_node_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: show_ast_node <node_id>");
        return;
    }
    
    logger.info("AST node inspection not yet implemented.");
}

void traverse_ast_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No AST available. Parse a file first.");
        return;
    }
    
    const char *order = args[0] ? args[0] : "inorder";
    logger.info("Traversing AST (%s)...", order);
    logger.info("AST traversal not yet implemented.");
}

void find_node_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: find_node <pattern>");
        return;
    }
    
    if (!ctx->current_tokens) {
        logger.error("No AST available. Parse a file first.");
        return;
    }
    
    logger.info("Searching for nodes matching: %s", args[0]);
    logger.info("Node search not yet implemented.");
}

void ast_stats_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No AST available. Parse a file first.");
        return;
    }
    
    size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
    logger.info("=== AST Statistics ===");
    logger.info("Source: %s", ctx->current_source ? ctx->current_source : "N/A");
    logger.info("Total tokens: %zu", token_count);
}

void breakpoint_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: breakpoint <token_index|line_number>");
        return;
    }
    
    int bp = atoi(args[0]);
    int *bp_ptr = malloc(sizeof(int));
    if (!bp_ptr) {
        logger.error("Memory allocation failed.");
        return;
    }
    
    *bp_ptr = bp;
    append_ll(&ctx->breakpoints, bp_ptr);
    logger.info("Breakpoint set at: %d", bp);
}

void step_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No tokens to step through. Parse a file first.");
        return;
    }
    
    size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
    if ((size_t)ctx->current_token_index >= token_count) {
        logger.error("Already at end of token stream.");
        return;
    }
    
    LINKED_LIST(token_atom_t) *current = ctx->current_tokens;
    for (int i = 0; i < ctx->current_token_index && current; i++) {
        current = current->next;
    }
    
    if (current) {
        logger.info("Step [%d]: ", ctx->current_token_index);
        print_token_atom(&current->data);
        ctx->current_token_index++;
    }
}

void continue_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No tokens to continue. Parse a file first.");
        return;
    }
    
    size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
    logger.info("Continuing from token %d...", ctx->current_token_index);
    
    LINKED_LIST(void) *bp = ctx->breakpoints;
    int next_bp = -1;
    
    while (bp) {
        int *bp_val = (int *)bp;
        if (*bp_val > ctx->current_token_index) {
            if (next_bp == -1 || *bp_val < next_bp) {
                next_bp = *bp_val;
            }
        }
        bp = bp->next;
    }
    
    if (next_bp != -1 && (size_t)next_bp < token_count) {
        ctx->current_token_index = next_bp;
        logger.info("Hit breakpoint at token %d", next_bp);
    } else {
        ctx->current_token_index = token_count;
        logger.info("Reached end of token stream.");
    }
}

void inspect_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: inspect <token_index|variable>");
        return;
    }
    
    if (!ctx->current_tokens) {
        logger.error("No tokens to inspect. Parse a file first.");
        return;
    }
    
    int index = atoi(args[0]);
    size_t token_count = ll_size((LINKED_LIST(void) *)ctx->current_tokens);
    
    if (index < 0 || (size_t)index >= token_count) {
        logger.error("Index %d out of range (0-%zu)", index, token_count - 1);
        return;
    }
    
    LINKED_LIST(token_atom_t) *current = ctx->current_tokens;
    for (int i = 0; i < index && current; i++) {
        current = current->next;
    }
    
    if (current) {
        logger.info("=== Inspecting Token[%d] ===", index);
        print_token_atom(&current->data);
    }
}

void watch_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: watch <expression>");
        return;
    }
    
    char *expr = strdup(args[0]);
    if (!expr) {
        logger.error("Memory allocation failed.");
        return;
    }
    
    LINKED_LIST(string) *watch_item = (LINKED_LIST(string) *)malloc(sizeof(LINKED_LIST(string)));
    if (!watch_item) {
        free(expr);
        logger.error("Memory allocation failed.");
        return;
    }
    
    watch_item->data = expr;
    watch_item->next = NULL;
    append_ll((LINKED_LIST(void) **)&ctx->watch_list, watch_item);
    logger.info("Added watch expression: %s", expr);
}

void backtrace_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->current_tokens) {
        logger.error("No parsing context available.");
        return;
    }
    
    logger.info("=== Backtrace ===");
    logger.info("Current position: Token %d", ctx->current_token_index);
    logger.info("Source: %s", ctx->current_source ? ctx->current_source : "N/A");
    
    int start = ctx->current_token_index - 3;
    if (start < 0) start = 0;
    
    LINKED_LIST(token_atom_t) *current = ctx->current_tokens;
    for (int i = 0; i < start && current; i++) {
        current = current->next;
    }
    
    for (int i = start; i < ctx->current_token_index + 3 && current; i++) {
        if (i == ctx->current_token_index) {
            logger.info("--> [%d]: ", i);
        } else {
            logger.info("    [%d]: ", i);
        }
        print_token_atom(&current->data);
        current = current->next;
    }
}

void help_handler(__attribute__((unused)) char **args, __attribute__((unused)) debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    logger.info("=== Debug Terminal Help ===");
    logger.info("\nGrammar Commands:");
    logger.info("  load_grammar <file>     - Load a grammar file");
    logger.info("  show_grammar            - Display current grammar");
    logger.info("  show_rule <name>        - Show specific rule");
    logger.info("  list_rules              - List all grammar rules");
    logger.info("  validate_grammar        - Validate current grammar");
    
    logger.info("\nParsing Commands:");
    logger.info("  parse_file <file>       - Parse a source file");
    logger.info("  parse_string <str>      - Parse a string");
    logger.info("  show_tokens             - Display parsed tokens");
    logger.info("  token_at <index>        - Show token at index");
    logger.info("  clear_tokens            - Clear current tokens");
    
    logger.info("\nAST Commands:");
    logger.info("  show_ast                - Display AST");
    logger.info("  show_ast_node <id>      - Show specific node");
    logger.info("  traverse_ast [order]    - Traverse AST");
    logger.info("  find_node <pattern>     - Find matching nodes");
    logger.info("  ast_stats               - Show AST statistics");
    
    logger.info("\nDebugger Commands:");
    logger.info("  breakpoint <pos>        - Set breakpoint");
    logger.info("  step                    - Step to next token");
    logger.info("  continue                - Continue to next breakpoint");
    logger.info("  inspect <index>         - Inspect token/variable");
    logger.info("  watch <expr>            - Add watch expression");
    logger.info("  backtrace               - Show current context");
    
    logger.info("\nUtility Commands:");
    logger.info("  help                    - Show this help");
    logger.info("  clear                   - Clear screen");
    logger.info("  history                 - Show command history");
    logger.info("  save_output <file>      - Save output to file");
    logger.info("  load_file <file>        - Load file content");
    logger.info("  set <option> <value>    - Set option");
    logger.info("  reset                   - Reset debug context");
    logger.info("  exit                    - Exit debugger");
}

void clear_handler(__attribute__((unused)) char **args, __attribute__((unused)) debug_context_t *ctx)
{
    printf("\033[2J\033[H");
}

void history_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!ctx->history) {
        logger.info("No command history.");
        return;
    }
    
    logger.info("=== Command History ===");
    LINKED_LIST(string) *current = ctx->history;
    int i = 0;
    
    while (current) {
        logger.info("%4d: %s", i++, current->data);
        current = current->next;
    }
}

void save_output_handler(char **args, __attribute__((unused)) debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: save_output <filename>");
        return;
    }
    
    logger.info("Saving output to %s", args[0]);
    logger.info("Output saving not yet implemented.");
}

void load_file_handler(char **args, __attribute__((unused)) debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0]) {
        logger.error("Usage: load_file <filename>");
        return;
    }
    
    char *content = load_file(args[0]);
    if (content) {
        logger.info("=== File Content: %s ===", args[0]);
        printf("%s\n", content);
        free(content);
    } else {
        logger.error("Failed to load file: %s", args[0]);
    }
}

void set_handler(char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (!args[0] || !args[1]) {
        logger.error("Usage: set <option> <value>");
        logger.info("Available options: step_mode");
        return;
    }
    
    if (strcmp(args[0], "step_mode") == 0) {
        ctx->step_mode = (strcmp(args[1], "true") == 0 || strcmp(args[1], "1") == 0);
        logger.info("step_mode set to: %s", ctx->step_mode ? "true" : "false");
    } else {
        logger.error("Unknown option: %s", args[0]);
    }
}

void reset_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    
    if (ctx->current_grammar) {
        free_grammar(ctx->current_grammar);
        ctx->current_grammar = NULL;
    }
    if (ctx->current_grammar_file) {
        free(ctx->current_grammar_file);
        ctx->current_grammar_file = NULL;
    }
    if (ctx->current_tokens) {
        free_ll((LINKED_LIST(void) *)ctx->current_tokens, (free_data_func_t)free_token_atom);
        ctx->current_tokens = NULL;
    }
    if (ctx->current_source) {
        free(ctx->current_source);
        ctx->current_source = NULL;
    }
    if (ctx->breakpoints) {
        free_ll(ctx->breakpoints, free);
        ctx->breakpoints = NULL;
    }
    
    ctx->current_token_index = 0;
    ctx->step_mode = false;
    
    logger.info("Debug context reset.");
}

void exit_command_handler(__attribute__((unused)) char **args, debug_context_t *ctx)
{
    logger_t logger = get_logger();
    logger.info("Exiting debug terminal...");
    ctx->running = false;
}

static void register_command(const char *name, void (*handler)(char **, debug_context_t *), 
                            const char *help, const char *usage)
{
    debug_command_t *cmd = malloc(sizeof(debug_command_t));
    if (!cmd) return;
    
    cmd->handler = handler;
    cmd->help_text = help;
    cmd->usage = usage;
    dict_set((DICT(void) **)&commands, name, cmd);
}

void init_commands(void)
{
    if (initialized)
        return;

    commands = (DICT(debug_command) *)new_dict();
    
    register_command("load_grammar", load_grammar_handler, 
                    "Load a grammar file", "load_grammar <file>");
    register_command("show_grammar", show_grammar_handler,
                    "Display current grammar", "show_grammar");
    register_command("show_rule", show_rule_handler,
                    "Show specific grammar rule", "show_rule <name>");
    register_command("list_rules", list_rules_handler,
                    "List all grammar rules", "list_rules");
    register_command("validate_grammar", validate_grammar_handler,
                    "Validate current grammar", "validate_grammar");
    
    register_command("parse_file", parse_file_handler,
                    "Parse a source file", "parse_file <file>");
    register_command("parse_string", parse_string_handler,
                    "Parse a string", "parse_string <str>");
    register_command("show_tokens", show_tokens_handler,
                    "Display parsed tokens", "show_tokens");
    register_command("token_at", token_at_handler,
                    "Show token at index", "token_at <index>");
    register_command("clear_tokens", clear_tokens_handler,
                    "Clear current tokens", "clear_tokens");
    
    register_command("show_ast", show_ast_handler,
                    "Display AST", "show_ast");
    register_command("show_ast_node", show_ast_node_handler,
                    "Show specific AST node", "show_ast_node <id>");
    register_command("traverse_ast", traverse_ast_handler,
                    "Traverse AST", "traverse_ast [order]");
    register_command("find_node", find_node_handler,
                    "Find matching nodes", "find_node <pattern>");
    register_command("ast_stats", ast_stats_handler,
                    "Show AST statistics", "ast_stats");
    
    register_command("breakpoint", breakpoint_handler,
                    "Set breakpoint", "breakpoint <pos>");
    register_command("bp", breakpoint_handler,
                    "Set breakpoint (alias)", "bp <pos>");
    register_command("step", step_handler,
                    "Step to next token", "step");
    register_command("s", step_handler,
                    "Step to next token (alias)", "s");
    register_command("continue", continue_handler,
                    "Continue to next breakpoint", "continue");
    register_command("c", continue_handler,
                    "Continue to next breakpoint (alias)", "c");
    register_command("inspect", inspect_handler,
                    "Inspect token/variable", "inspect <index>");
    register_command("watch", watch_handler,
                    "Add watch expression", "watch <expr>");
    register_command("backtrace", backtrace_handler,
                    "Show current context", "backtrace");
    register_command("bt", backtrace_handler,
                    "Show current context (alias)", "bt");
    
    register_command("help", help_handler,
                    "Show help", "help");
    register_command("?", help_handler,
                    "Show help (alias)", "?");
    register_command("clear", clear_handler,
                    "Clear screen", "clear");
    register_command("cls", clear_handler,
                    "Clear screen (alias)", "cls");
    register_command("history", history_handler,
                    "Show command history", "history");
    register_command("save_output", save_output_handler,
                    "Save output to file", "save_output <file>");
    register_command("load_file", load_file_handler,
                    "Load file content", "load_file <file>");
    register_command("set", set_handler,
                    "Set option", "set <option> <value>");
    register_command("reset", reset_handler,
                    "Reset debug context", "reset");
    register_command("exit", exit_command_handler,
                    "Exit debugger", "exit");
    register_command("quit", exit_command_handler,
                    "Exit debugger (alias)", "quit");
    register_command("q", exit_command_handler,
                    "Exit debugger (alias)", "q");
    
    initialized = true;
}

static char *get_command_name(const char *input)
{
    static char name[256];

    sscanf(input, "%s", name);
    return name;
}

static int arg_size(const char *input)
{
    int size = 0;
    const char *ptr = input;

    while (*ptr) {
        while (*ptr && *ptr == ' ')
            ptr++;
        if (*ptr && *ptr != ' ')
            size++;
        while (*ptr && *ptr != ' ')
            ptr++;
    }
    return size - 1;
}

static char **get_command_args(const char *input)
{
    int size = arg_size(input);
    char **args = malloc(sizeof(char *) * (size + 1));
    char *token = strtok((char *)input, " \t\n\r");
    size_t token_len = 0;

    memset(args, 0, sizeof(char *) * (size + 1));
    if (!args)
        return NULL;
    token = strtok(NULL, " \t\n\r");
    for (int i = 0; i < size; i++) {
        if (!token)
            break;
        token_len = strlen(token);
        args[i] = malloc(sizeof(char) * (token_len + 1));
        memset(args[i], 0, token_len + 1);
        strncpy(args[i], token, token_len);
        token = strtok(NULL, " \t\n\r");
    }
    return args;
}

void command_handler(const char *input, debug_context_t *ctx)
{
    char *name = get_command_name(input);
    char **args = get_command_args(input);
    debug_command_t *res = dict_get((DICT(void) *)commands, name);

    printf("Command received: (%s)\n", name);
    for (int i = 0; args[i] != NULL; i++) {
        printf("  Arg[%d]: %s\n", i, args[i]);
    }
    if (!res) {
        printf("Unknown command: (%s)", input);
        for (int i = 0; args[i] != NULL; i++)
            free(args[i]);
        free(args);
        return;
    }
    printf("handling command: %s\n", name);
    res->handler(args, ctx);
    for (int i = 0; args[i] != NULL; i++)
        free(args[i]);
    free(args);
}
