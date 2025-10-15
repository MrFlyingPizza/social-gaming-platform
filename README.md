# 373-25-okroshka

## Table of Contents
- [Setup Dev Container Environment](#setup-dev-container-environment)
- [Directory Information](#directory-information)
- [Development Information](#development-information)
  - [Build](#build)
  - [Run](#run)
  - [Code Formatting](#code-formatting)
  - [Installing cmake CPM (if needed)](#installing-cmake-cpm)

## Setup Dev Container Environment
Visual Studio Code should do this automatically. See [instructions for setting up the dev container.](./setup-dev-container.md).

<!-- =================================================== -->

## Directory Information
- Top level directory information
```
373-25-okroshka/
├── .devcontainer/devcontainer.json
├── .github/
│   └── workflows/
│       ├── build-image.yaml
│       └── publish-dev-image.yaml
├── cmake/CPM.cmake
├── games/
│    └── rock-paper-scissors.game
├── lib/
│   ├── game/...
│   ├── logic/...
│   ├── networking/...
│   └── CMakeLists.txt
├── tools/
│   ├── client-ftxui/...
│   ├── logic/...
│   ├── networking/...
│   └── CMakeLists.txt
├── .clang-format
├── .gitignore
├── CMakeLists.txt
├── CONTRIBUTING.txt
├── dev.Dockerfile
├── README.md
├── setup-dev-container.md
└── webchat.html
```

<!-- =================================================== -->

## Development Information

### Build
```bash
# Run commands in root
rm -rf build 

# create an out-of-source build dir and configure
cmake -S . -B build -G "Unix Makefiles" 

# build the parser demo only
cmake --build build --target sg_demo -j

# or to build all:
cmake --build build -j
```

### Run
```bash
# run commands in /build dir
cd build

make # if rebuild required

./bin/sg_demo ../games/rock-paper-scissors.game
```

### Testing (ParseTest.cpp)

```bash
# create an out-of-source build dir and configure, setting BUILD_TESTING to ON
cmake -S . -B build -G "Unix Makefiles" -DBUILD_TESTING=ON

# build, additionally targeting the test file to ensure creation
cmake --build build --target parse_test -j
```

### Code Formatting
Using `clang-format` with a Google-based style for consistent C++ code

#### Configuration
- Style configuration is defined in `.clang-format`
- Based on Google C++ style with custom tweaks:
  - 4-space indentation
  - 100 character line limit
  - Left-aligned pointers (`int* ptr` not `int *ptr`)

#### Usage Options

**Manual formatting:**
```bash
# Format single file
clang-format -i src/demo.cpp

# Format all C++ files
find . -name "*.cpp" -o -name "*.h" | xargs clang-format -i
```

**CMake integration:**
```bash
cd build

# Format all source files
make format

# Check if formatting is needed (useful for CI)
make format-check
```

**VS Code integration:**
- Install the C/C++ extension
- Add to settings.json:
    ```json
    {
    "C_Cpp.clang_format_style": "file",
    "editor.formatOnSave": true,
    "editor.defaultFormatter": "ms-vscode.cpptools"
    }
    ```
<!-- =================================================== -->

### Installing cmake CPM
- Only do the following if root does not contain `cmake/CPM.cmake`
```bash
mkdir -p cmake
wget -O cmake/CPM.cmake https://github.com/cpm-cmake/CPM.cmake/releases/latest/download/get_cpm.cmake
```
