# Automatic differentiation

## Context

This project was in development for the month of December 2026, for a class on numerical methods.  Given an expression of a function and a point, it (1) evaluates the function, (2) computes the gradient using forward mode automatic differentiation, (3) computes the gradient again using finite differences, and (4) outputs a LaTeX `forest` of the expression (bonus feature!).

## How to use

Open a terminal in the directory containing `src/`.  Enter `./build/autodiff <expression>`, replacing `<expression>` by an expression matching the [grammar](docs/grammar.md) for expressions, e.g., `(+ (* x y) (cos x))`.

Alternatively, you can run the tests for the program by entering `./build/autodiff --compare test-results`.  You can replace `test-results` by any directory of your choosing.

## How to build

Open a terminal in the directory containing `src/`, then execute the following commands in order:
1. `cmake -B build`
2. `cmake --build build`

The executable will then be at `build/autodiff`.

## AI disclaimer

This project (including any documentation, whatever) is written without the use of generative AI.  [All I have are my scruples](https://codeberg.org/ethical-foss/ai-free-foss-alternatives/src/branch/main/why_not_llms.md).
