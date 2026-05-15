# Recursive-descent expression evaluator (Lab 11)

This small project implements a recursive-descent parser and evaluator for arithmetic expressions using a hand-written parser and a Flex lexer.

Supported features

- Integer literals (positive integers)
- Parentheses for grouping: `(` and `)`
- Binary operators with the proper precedence and associativity:
  - Multiplicative: `*` and `/` (higher precedence, left-associative)
  - Additive: `+` and `-` (lower precedence, left-associative)

Notes
- Integer division uses C integer division semantics (truncates toward zero).
- Division by zero is detected at runtime; the program prints `Division by zero` and exits with status 1.
- On syntax errors the program prints `Syntax Error` and exits with status 1.

Files

- `recursive_descent.l` — Flex lexer (tokenizes numbers, operators, parentheses and newline).
- `recursive_descent.c` — Recursive-descent parser and evaluator. Key functions:
  - `E()` / `E1()` — handles additive expressions
  - `P()` / `P1()` — handles multiplicative expressions (`*` and `/`)
  - `T()` — factors (numbers and parenthesized expressions)

Build

Requires `flex` and a C compiler (`clang`/`gcc`). From the project folder run:

```bash
cd Lab11/recursive-descent-parsing-expression-evaluator
flex recursive_descent.l
clang -std=c11 recursive_descent.c lex.yy.c -o recursive_descent
```

If `lex.yy.c` is already generated in the folder you can skip `flex`.

Run

The program reads a single expression per invocation from stdin and prints the evaluated integer result followed by a newline.

Examples

```bash
# after building
printf "3+4*2\n" | ./recursive_descent    # prints 11
printf "(1+2)*5\n" | ./recursive_descent  # prints 15
printf "10/2+3\n" | ./recursive_descent   # prints 8
```

Error cases

- Syntax errors: prints `Syntax Error` and exits.
- Division by zero: prints `Division by zero` and exits.

