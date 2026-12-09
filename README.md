# Automatic differentiation

## How to use

Open a terminal in the directory containing `src/`.  Enter `./build/autodiff <expression>`, replacing `<expression>` by an expression matching the [grammar](docs/grammar.md) for expressions, e.g., `(+ (* x y) (cos x))`.

Alternatively, you can run the tests for the program by entering `./build/autodiff --compare test-results`.  You can replace `test-results` by any directory of your choosing.

## How to build

Open a terminal in the directory containing `src/`, then execute the following commands in order:
1. `cmake -B build`
2. `cmake --build build`

The executable will then be at `build/autodiff`.
