# 02 · jacklang (C, then C++) — August to September 2023

Second attempt at the same C-like language. I first wrote it in C, which
went much further than 01. Then I started a cleaner C++ rewrite with documentation
and unit tests. The binary is called `cl` and source files use `.cl`.

## Pipeline (both versions)

```
source → tokenizer (lines/words) → grammar rules (backtracking) → CPT → AST → LLVM IR
```

The **CPT** (concrete parse tree) is the raw output of the grammar. It is then turned
into an **AST** that is easier to compile. Both trees are written to `log/cpt.json` and
`log/ast.json` for debugging.

### `C/` (Aug 21 – Sep 7, 2023)

- Grammar rules in `src/grammar/`: program, functions (declaration and call), types,
  variables, operations, comparisons, conditions, loops, `return`.
- AST in `src/ast/`, with a variable context.
- Code generation in `src/compiler/llvm/` with the **LLVM-C API**. The module is printed
  and written to `test.ll`.
- Supports `int` functions with parameters, local variables and reassignment,
  `+=`/`-=`, arithmetic, comparisons (`== != < > <= >=`), `if / else if / else`, `while` and `for`.
- `test.s` + `test.c`: `count_10` compiled with `llc` and called from C.

### `Cpp/` (Sep 7 – Sep 15, 2023)

- A C++ rewrite. `src/CPT/Packrat/` is the backtracking parser (save, rollback and commit on a
  position stack, with no memoization despite the name). `src/CPT/Grammar/` has one class per rule.
- AST + LLVM code generation through the LLVM C++ API (`src/Compiler/LLVM/`).
- Documentation in [`Cpp/doc/`](Cpp/doc/README.md): the grammar in ANTLR-like notation, the code architecture,
  and the testing approach.
- Unit tests written with [CppTester](https://github.com/pulk66-s/CppTester), a Jest-style C++
  test library I wrote, run in GitHub Actions (see `../.github/`, now inactive).

## Example

`C/tests/files/loop/for/count10.cl`:

```c
int count_10() {
    int a = 0;

    for (a = 1; a < 10; a += 1) {
        a = a + 1;
    }
    return a;
}
```

`C/tests/files/conditions/is_null.cl`:

```c
int is_major(int n) {
    if (n < 0) {
        return 0;
    } else if (n < 18) {
        return 1;
    } else if (n < 100) {
        return 2;
    }
    return 3;
}
```

## Build and run

Requires `gcc`/`g++` and LLVM development libraries (`llvm-config`).

```bash
cd C
make                                          # builds ./cl (with -fsanitize=address)
./cl tests/files/loop/for/count10.cl          # prints tokens, CPT, AST, writes test.ll
llc test.ll -o test.s && gcc test.c test.s && ./a.out
make run_tests                                # home-made C unit tests, run under valgrind

cd ../Cpp
make                                          # builds ./cl
make run_tests                                # needs CppTester installed
```

## Status

Experimental. The C version is the most complete of the two. Its function calls are
parsed but marked "not working" in the history. The C++ rewrite stopped once
variable declarations, conditions and functions were parsed and documented. `C/res`
is a stray file (a copy of the `fopen(3)` man page).
