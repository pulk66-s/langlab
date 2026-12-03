# langlab

Programming languages, parsers, interpreters and compilers, 2023 → 2026.

This repository collects seven projects by Hugo Marrassé, each one written while
learning how a language implementation is put together: hand-written parser
combinators, concrete and abstract syntax trees, tree-walking evaluation, LLVM IR
generation, grammars loaded at runtime, and finally a host program where parsers
and compiler backends are plugins loaded through FFI.

None of these projects is a finished product. They are kept as they were, with their
full git history, because together they show how the design ideas evolved from one
attempt to the next.

**Where this led:** [trust](https://github.com/trust-env/trust), a declarative DSL
that compiles `.tr` files into Rust services (HTTP/gRPC APIs, MCP servers, Postgres
migrations, OAuth and more). It is my most mature language project, and the ideas
explored here led to it.

## Timeline

| Folder | Period | Written in | Approach | Highlights | Commits |
| --- | --- | --- | --- | --- | --- |
| [`01-jacklang-cpp-2023`](01-jacklang-cpp-2023) | Mar 2023 | C++ | Parser combinators → AST → LLVM IR (LLVM 15 C++ API) | Typed `int` functions, arguments, local variables, `return`, `+ - *` lowered to LLVM. The generated IR is linked against a C harness | 15 |
| [`02-jacklang-2023`](02-jacklang-2023) | Aug – Sep 2023 | C, then C++ | Tokenizer → backtracking grammar → concrete parse tree → AST → LLVM IR | C version: `if / else if / else`, `while`, `for`, `+=`, comparisons, compiled to native code with `llc`. C++ rewrite: documented grammar, Jest-style unit tests, GitHub Actions CI | 53 |
| [`03-java-expr-parser-2023`](03-java-expr-parser-2023) | Oct – Nov 2023 | Java | Precedence-driven expression factory → expression tree → evaluator | REPL, variables, `^`, `!`, `sin`/`cos`/`sqrt`/…, **symbolic simplification** (`2 * x + 3 * x` → `(5.0 * x)`), 7 test suites | 55 |
| [`04-lisp-parser-2024`](04-lisp-parser-2024) | Jan 2024 | Haskell | Monadic parser combinators written from scratch → AST → evaluator | Own `Functor` / `Applicative` / `Monad` / `Alternative` instances; parses `defun`, calls and n-ary arithmetic | 1 |
| [`05-jl-2024`](05-jl-2024) | Feb – Mar 2024 (Haskell branch Jun – Jul 2024) | Rust (started in C, rewritten in Haskell on a branch) | **Grammar file read at runtime** → generated parser → CST → AST → textual LLVM IR | EBNF-like `.grammar` format (`&`, `\|`, `*`, `?`, ranges), function definitions with typed parameters, `if/else`, IR emitted as text | 64 |
| [`06-anylang-c-2025`](06-anylang-c-2025) | Nov – Dec 2025 | C | Grammar file → rule dictionary → grammar-driven tokenizer | Generic `DICT` / linked-list / `RESULT` macros in C, interactive grammar debugger with readline, breakpoints and stepping | 6 |
| [`07-anylang-rust-2026`](07-anylang-rust-2026) | Feb 2026 | Rust | Host program + **parser and backend plugins** (`cdylib` loaded via `libloading`), JSON AST between them, LLVM backend via `inkwell` | Backend handles `defun`, `if`, `<=`, `+ - *` and recursion. It targets `tests/test.lisp` (recursive `factorial`) and produces a native executable (`llc` + `gcc`). Side branches: a parser for ANTLR4 `.g4` grammars and an IR stage | 9 |

Commit counts include commits from side branches kept in history (`git log --full-history --no-merges -- <folder>`).

## How the design ideas evolved

- **Parsing technique.** Parser combinators written by hand in C++ (`Many`, `Either`,
  `Char`; 01). Then backtracking grammar functions with explicit save, rollback and
  commit (02). Then a precedence table in Java that splits the input on the
  lowest-priority operator (03). Then proper monadic combinators in Haskell (04).
- **Grammar as data.** Up to 04 the grammar is code. In 05 it becomes a `.grammar`
  file read at runtime, which builds the parser before the source file is read. 06
  rewrites that loader in C and adds a debugger to inspect rules and tokens. 07 goes
  one step further: the language itself is a plugin, and a side branch parses ANTLR4
  `.g4` grammars.
- **Separate trees.** 02 introduces a separate concrete parse tree (CPT) and abstract
  syntax tree, and later projects keep that split (`cst/` and `ast/` in 05,
  `cst.rs` and `ast.rs` on the 07 branches).
- **Code generation.** LLVM through thin C++ wrappers (01, 02/Cpp), the LLVM-C API
  (02/C), IR written out as plain text with no LLVM dependency (05), and finally
  `inkwell` with `llc-18` and `gcc` to produce a real executable (07).
- **Contracts between stages.** 07 makes the boundary explicit. A parser exports
  `parser_name` / `parse` / `free_string` as C functions and returns JSON. A backend
  exports `backend_name` / `compile`. The host program knows nothing about Lisp or LLVM.
- **Testing.** Criterion (01). A Jest-style C++ test library I wrote myself, run in
  GitHub Actions (02). A small Java test harness (03). `#[test]` grammar tests in Rust (05).

## What I learned

- Parsing is the easy part to start and the hard part to finish. Every project gets
  a working parser quickly, and most of them stop at the point where semantics
  (scopes, types, calls across functions) have to be designed.
- Keeping a concrete tree separate from the abstract one makes both the parser and
  the code generator simpler, and makes debugging easier (02 writes both trees to
  `log/*.json`).
- Reading a grammar as data instead of writing it as code makes it much faster to
  try out syntax, but it moves the difficulty into error reporting and tooling. That
  is why 06 is mostly a debugger.
- Emitting LLVM IR by hand (05) teaches what SSA, `alloca`/`load`/`store` and basic
  blocks really are. Using `inkwell` (07) is the productive choice once that is understood.
- Clear interfaces (a C ABI, a JSON AST) are what let the parts be replaced
  independently. The same idea is the base of trust.
- Rewriting the same language in C, C++, Rust and Haskell showed me what each
  language makes easy: ownership in Rust, combinators in Haskell, and how much has to
  be built by hand in C.

## Layout

```
langlab/
├── 01-jacklang-cpp-2023/       C++ · parser combinators + LLVM C++ API
├── 02-jacklang-2023/
│   ├── C/                      C · CPT/AST + LLVM-C, loops and conditions
│   └── Cpp/                    C++ rewrite · documented grammar, unit tests
├── 03-java-expr-parser-2023/   Java · expression REPL with symbolic simplification
├── 04-lisp-parser-2024/        Haskell · monadic parser combinators (stack)
├── 05-jl-2024/                 Rust · runtime grammar → parser → LLVM IR text
├── 06-anylang-c-2025/          C · grammar loader + interactive grammar debugger
└── 07-anylang-rust-2026/       Rust workspace · FFI plugins + inkwell LLVM backend
```

Each folder has its own README with an example program from its tests and build
instructions.

## History

Each folder used to be a separate repository. It was imported here with its full
commit history (dates and messages unchanged), so `git log -- <folder>` shows how
that project was built. Side branches that never reached the main branch were kept
as archive merge commits: `hs` (Haskell rewrite) in 05, `exp` and `g4` in 07. Their
commits can be browsed, but the files in each folder are those of the main branch.
Compiled binaries were removed from history during the import.

`02-jacklang-2023/.github/workflows/` is the original CI configuration of that
repository. GitHub does not run it from a subfolder.
