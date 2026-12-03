# 05 · JL — grammar-driven compiler in Rust — February to March 2024

JackLang again, but this time **the grammar is not code**. The compiler reads a
`.grammar` file at startup, builds a parser from it, parses the source file into a
concrete syntax tree, converts it to an AST, and writes LLVM IR as plain text.

## Pipeline

```
grammar/test.grammar ─► cst::parser::gen (parser generator)
                                │
source.jl ──────────────────────► CST ─► ast::parse ─► AST ─► comp::compile ─► LLVM IR (text)
```

- `src/cst/`: grammar loader and combinators. Atoms (`char`, `string`, `num`) and logic
  (`and`, `or`, `maybe`, `repeat`, `array`, sub-parser calls), with an environment of named rules.
- `src/ast/`: functions (definition, parameters, body), variables, expressions (binop, identifier,
  number, value, `return`) and conditions.
- `src/comp/llvm/`: a small IR builder (module, function, block, `br`, `ret`, binops, types)
  where every object implements `to_llvm_ir() -> String`. It does not depend on the LLVM libraries.

## Grammar format (excerpt of `grammar/test.grammar`)

```
main = function_def;

function_def = function_def_keyword
    & spaces & word & spaces
    & '(' & function_def_args? & ')' & spaces
    & "->" & spaces & type & spaces
    & '{' & spaces & function_def_body & spaces & '}';

possible_letter = ['a'..'z'] | ['A'..'Z'];
number = [0..9]*;
```

`&` is a sequence, `|` an ordered choice, `*` repetition, `?` optional, and
`['a'..'z']` a character range.

## Example programs (`tests/`)

```rust
fn add(int x, int y) -> int {
    return x + y;
}
```

```rust
fn isEven(int x) -> bool {
    if (x % 2 == 0) {
        return true;
    } else {
        return false;
    }
}
```

## Build and run

```bash
cargo build
cargo run -- grammar/test.grammar tests/add.jl   # grammar first, then the source file
cargo test                                       # grammar unit tests (src/tests/)
```

The program prints the generated parser, the CST, the AST and finally the LLVM IR.

## History

The history of this folder contains three implementations of the same idea:

- **C** (Feb 17 – 29, 2024): CST → AST → evaluator with an interactive prompt for additions
  and subtractions, plus end-to-end tests driven by a Python script.
- **Rust** (Feb 29 – Mar 30, 2024): the code in this folder.
- **Haskell** (Jun – Jul 2024, `hs` branch, kept as an archive merge): a Stack project with a
  grammar parser and parser creation from grammar files. It is not in the working tree. Use
  `git log --full-history -- 05-jl-2024` to see it.

## Status

Experimental. Functions, parameters, binary operations and `return` go through the
whole pipeline. Lowering of conditions to IR was being reworked in the last commits
(March 30, 2024).
