# 06 · anylang (C) — November to December 2025

First step of *anylang*, a tool meant to handle **any language described by a grammar
file**. This C version loads a grammar, tokenizes input files with it, and comes with
an interactive debugger for grammars and token streams. The default grammar is called
`holyc` and is only a starting point.

## Design

- `src/grammar.c`, `src/grammar/`: reads `name = value;` rules into a dictionary. Values
  can be a character range (`[0-9]`), a call to another rule, or one-or-more (`+`). The entry
  point is `program`.
- `src/token.c`: grammar-driven tokenizer that produces a token list from a file.
- `inc/dict.h`, `inc/linked_list.h`, `inc/result.h`: generic containers and a Rust-style `RESULT(T)`
  type, all written with C macros.
- `src/debug/` (`holyc_debug`): a readline REPL with tab completion and history, plus commands
  to load grammars, list and show rules, parse strings or files, show tokens, and set
  breakpoints, step, continue and backtrace. See `QUICK_REFERENCE.txt`.

## Example

`grammar/holyc.grammar`:

```
digit = [0-9];

number = digit+;

program = number;
```

`tests/test.hc` contains `123`.

## Build and run

Requires `clang` and `libreadline`.

```bash
make                                   # builds ./holyc and ./holyc_debug
./holyc tests/test.hc                  # prints the grammar and the token list
./holyc_debug                          # interactive grammar debugger
```

Example debugger session:

```
debug> load_grammar grammar/holyc.grammar
debug> list_rules
debug> parse_string 123
debug> show_tokens
debug> breakpoint 1
debug> step
```

`test_debug.sh`, `test_autocomplete.sh`, `demo_debug.sh` and `comprehensive_test.sh` drive the debugger
from the shell.

## Status

Early prototype (6 commits). Only ranges, rule calls and `+` are supported in grammars,
and there is no AST or code generation yet. The idea continued in Rust in
[`07-anylang-rust-2026`](../07-anylang-rust-2026).
