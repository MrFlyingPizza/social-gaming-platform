# Logic - Interpreter
- Implementation of the Rules Interpreter from parsed game files

## Core Idea
- Treat `sg::GameSpec` (the parsed spec) as input
- Build an Interpreter with a small Environment (constants, variables, players, audience, and a “local scope” for fresh variables like the loop variable `round`)
- Each rule category (ControlStructures, ListOperations, etc.) exposes pure functions like `execFor`, `execMessage`, etc., which accept `sg::Rule` and a mutable `Context`
- The Interpreter does a single-pass, stack-based walk (no threads needed) and dispatches by `rule.kind`

## Development Info
- Stubs here do not implement semantics yet; they validate attrs/expr presence, show what they’d read/write, and print to `std::cout` so you can see flow similar to your pretty-printer
- For now, focused on a clear seam: `parser → interpreter (pure CPU) → adapters to networking/UI later`

**Running the Demo**
```bash
# run commands in /build dir
cd build

make # if rebuild required

./bin/sg_interpreter_demo ../games/rock-paper-scissors.game

./bin/sg_interpreter_demo ../games/rock-paper-scissors.game --parse-output
```

## Separation of Components
Each of the following headings have been given their own `.cpp` and `.h` files. This allows for independent development & testing of each component

**Control Structures**
- For (each element of a list)
- General Looping
- Parallel for (each)
- Inparallel
- Match

**List Operations**
- Extend
- Reverse
- Shuffle
- Sort
- Deal
- Discard

**Timing**
- Timer

**Human Input**
- Input Choice
- Input Text
- Input Range
- Input Vote

**Output**
- Message
- Scores

**Variables & Expressions**
- Assignment
- Numerical Attributes
- List Attributes
