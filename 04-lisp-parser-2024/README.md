# 04 · Lisp parser in Haskell — January 2024

A Lisp parser built on **parser combinators written from scratch** in Haskell, with no
parsing library, plus a small arithmetic evaluator.

## Design

- `src/AST.hs` defines the AST (`Number`, `Keyword`, `Symbol`, `BinOp`, `DefFunc`, `CallFunc`) and a
  `newtype Parser a = Parser { run :: String -> Either String (a, String) }`, with
  hand-written `Functor`, `Applicative`, `Monad` and `Alternative` instances.
- `src/Parser.hs` has the primitives: `satisfy`, `char`, `string'`, `alpha`.
- `src/Program.hs` has the grammar: s-expressions, `defun` with an argument list, function calls,
  n-ary `+ - * /`, numbers and names.
- `src/Eval.hs` evaluates arithmetic (`+` as a sum, `*` as a product, `/` as a fold with a
  division-by-zero check).
- `src/Macro.hs` is an unfinished pass meant to replace function calls with their definitions.
- `src/LispInterpreter.hs` is a REPL loop stub that echoes its input.

## Example

`app/Main.hs` parses this program and prints the resulting AST:

```lisp
(defun double (x) (* x 2))
```

## Build and run

Requires [Stack](https://docs.haskellstack.org/).

```bash
stack build
stack run
```

## Status

Work in progress, imported as a single commit. `AST`, `Parser` and `Program` type-check
on their own. `Macro.hs` does not compile yet, and `app/Main.hs` imports it, so the
executable does not build as it stands. The test suite is the Stack template
placeholder. Building a parser from a grammar comes back in the Haskell branch of
[`05-jl-2024`](../05-jl-2024).
