# 01 · jacklang (C++) — March 2023

My first compiler attempt: a small C-like language parsed with hand-written parser
combinators in C++ and compiled to LLVM IR through the LLVM 15 C++ API.

## Pipeline

```
source (.jl) → Parser (combinators) → AST → LLVM wrappers → LLVM IR (printed)
```

- `src/Parser/` contains the combinators (`Char`, `Many`, `Either`, `Space`, `Token`)
  and the grammar rules built from them (`Num`, `VarName`, `VarDef`, `Binop`,
  `FuncDef`, `FuncCall`, `Ret`, `Type`, `Line`, `Expr`).
- `src/AST/` has one node class per construct. Each node prints itself and implements `gen()`.
- `src/LLVM/` contains thin wrappers around `llvm::IRBuilder`: `Module`, `Function`, `Block`,
  `Alloca`, `Store`, `Load`, `Operation`, `Ret`, `Constant`, plus a name generator.

## Example

`tests/jl/binop/varadd.jl`:

```c
int func() {
    int a = 40;
    int b = 2;
    return a + b;
}
```

The IR it produces is committed as `test.llc`:

```llvm
define i32 @func() {
entry:
  %a = alloca i32, align 4
  store i32 40, ptr %a, align 4
  %b = alloca i32, align 4
  store i32 2, ptr %b, align 4
  %0 = load i32, ptr %a, align 4
  %1 = load i32, ptr %b, align 4
  %2 = add i32 %0, %1
  ret i32 %2
}
```

`main.c` is a C harness that declares `extern int func();` and prints its result.

## Build and run

Requires `g++`, LLVM 15 (`-lLLVM-15`), and [Criterion](https://github.com/Snaipe/Criterion) for the unit tests.

```bash
make                                        # builds ./jacklang
./jacklang tests/jl/binop/varadd.jl         # prints the AST and the LLVM IR
llc test.llc -o test.s && gcc main.c test.s && ./a.out   # prints 42
make unit_tests                             # Criterion tests in tests/unit/
```

## Tests

- `tests/jl/` contains sample inputs grouped by feature (`binop`, `funcCall`, `funcDef`, `num`,
  `ret`, `var`, `varDef`, `misc`).
- `tests/unit/` contains Criterion tests that check the parser output against the expected AST
  (numbers, variables, `=`, binary operations).

## Status

Experimental, written in 4 days (15 commits). Only `int` exists as a type. The parser
handles `+ - * / %`, and the code generator lowers `+ - *`. Function calls are parsed
but not compiled. The parser prints debug traces to stdout. The next attempt is
[`02-jacklang-2023`](../02-jacklang-2023).
