# Logic v2
Game logic interpreter and rule engine for the Social Gaming platform

## Project Structure
```
lib/
└── logic-v2/
    ├── include/
    │   ├── Game/
    │   │   └── <.h files here>
    │   ├── Interpreter/
    │   │   └── <.h files here>
    │   ├── Parser/
    │   │   └── <.h files here>
    │   ├── RuleVariants/
    │   │   └── <.h files here>
    │   └── Utils/
    │       └── <.h files here>
    ├── src/
    │   ├── Game/
    │   │   └── <.cpp files here>
    │   ├── Interpreter/
    │   │   └── <.cpp files here>
    │   └── Parser/
    │       └── <.cpp files here>
    ├── CMakeLists.txt
    └── README.md
tools/
└── logic-v2/
    ├── include/
    │   └── PrintHelper.h
    ├── src/
    │   ├── GameDemo.cpp
    │   ├── InterpreterDemo.cpp
    │   ├── ParseDemo.cpp
    │   └── PrintHelper.cpp
    └── CMakeLists.txt            
```
> Generated with [tree.nathanfriend.com](https://tree.nathanfriend.com/)

## Development Info

**Running the Demo**
```bash
# Run commands in /build directory
cd build

# Rebuild desired target as needed
make sg_interpreter_demo

# Run interpreter demo (optional parse output)
./bin/sg_interpreter_demo ../games/rock-paper-scissors.game [--parse-output]

# Run game demo
./bin/sg_game_demo ../games/rock-paper-scissors.game
```

```bash
# Run parse demo
./bin/sg_parse_demo ../games/rock-paper-scissors.game

# Print readable tree (named nodes only)
./bin/sg_parse_demo ../games/rock-paper-scissors.game --raw

# Print full tree (all nodes including punctuation, keywords, etc.)
./bin/sg_parse_demo ../games/rock-paper-scissors.game --raw-all
```

## Implementation Info
**1. Interpreter Runtime:** `Internal.h`, `Interpreter.h`, and `Interpreter.cpp`. These 3 files form the *runtime core*, owning the rule stack and outbound message queue.

**2. RuleVariants:** All variants exist within the `RuleVariants` directory. These files are what defines each rule type and how we will `std::visit` them. `ControlStructures.h` and `Output.h` are the main rules that touch outbound rules; other rules (list ops, timing, input) will *initially* only interact with rule stack or environment.

**3. Game Integration:** This is how we hook the interpreter up with the Game system. `Game.h` and `Game.cpp` are the main runners for this, while `GameDemo.cpp` will be used to demonstrate functionality. This is the glue layer that lets the game driver use the interpreter and outbound event model.