# 03 · Java expression parser — October to November 2023

An interactive parser, evaluator and **symbolic simplifier** for mathematical
expressions, written in Java with no dependencies.

## Design

- `Interpreter/Console.java` is a REPL that reads a line, runs special commands (`exit`)
  or parses the line as an expression.
- `Expression/ArithmeticExpressionFactory.java` holds a precedence table
  (declaration < `+ -` < `! * / ^` < function calls and parentheses). The factory tries
  each level in order, and each expression class splits the input around its operator.
- Every node (`Addition`, `Subtraction`, `Multiplication`, `Division`, `Power`,
  `Factorial`, `Parantheses`, `Function`, `Number`, `Variable`, `Declaration`)
  implements evaluation, simplification and `toString()`.
- `Context/Environnement.java` stores variables (`x = 3`). Built-in functions are
  `sin`, `cos`, `tan`, `sqrt`, `abs` and `log`.
- Errors: `SyntaxError`, `VariableNotExistError`. Division by zero evaluates to an empty `Optional`.

## Examples (from `Tests/`)

| Input | Expected by the tests |
| --- | --- |
| `5!` | `120.0` |
| `1 + 5! + 1` | `122.0` |
| `42 / 3 / 2` | `7.0` |
| `(2 + 3) * (3 + 4)` | `35.0` |
| `42 / 0` | no value |
| `x + x + x + x + x` | simplified to `(5.0 * x)` |
| `2 * x + 3 * x` | simplified to `(5.0 * x)` |
| `x + y + x + y + x + y + x + y + x + y` | simplified to `((5.0 * x) + (5.0 * y))` |
| `x * 0 + y * 1` | simplified to `y` |

## Build and run

Requires a JDK.

```bash
make            # javac -d out ...
make run        # starts the REPL (type `exit` to quit)
make run_tests  # compiles and runs the custom test runner (Tests/Main.java)
```

Without make:

```bash
javac -d out $(find src -name "*.java") && java -cp out Main
```

## Tests

`Tests/` is a small test harness I wrote (`TestSuite`, `TestResult`). It has one suite per
operation (addition, subtraction, multiplication, division, power, parentheses,
factorial), covering both evaluation and simplification.

## Status

Complete for what it set out to do: a one-month project (55 commits) about
expression trees, operator precedence and algebraic simplification.
