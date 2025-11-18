# Logic v2
Game logic interpreter and rule engine for the Social Gaming platform

## Project Structure
```
logic-v2/
├── include/                
│   ├── Game/               
│   ├── Interpreter/        
│   ├── RuleVariants/       
│   └── Utils/              
├── src/                
│   ├── Game/             
│   ├── Interpreter/      
│   └── RuleVariants/    
├── CMakeLists.txt         
└── README.md               
```
> Generated with [tree.nathanfriend.com](https://tree.nathanfriend.com/)

## Development Info

**Running the Demo**
```bash
# Run commands in /build directory
cd build

# Rebuild if needed
make

# Run interpreter demo
./bin/sg_interpreter_demo ../games/rock-paper-scissors.game

# Run with parse output
./bin/sg_interpreter_demo ../games/rock-paper-scissors.game --parse-output
```
