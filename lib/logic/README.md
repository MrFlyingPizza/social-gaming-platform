# Logic - Tree Parser
Implementation of the `Logic` portion of the Social Gaming Platform

## Table of Contents
- [Development Information](#development-information)
- [Code Information](#code-information)
  - [Core Ideas](#core-ideas)
  - [Access Examples](#access-examples)
- [Directory Information](#directory-information)

<!-- =================================================== -->

## Development Information
- Development information found in root `README.md`
- In `demo.cpp` you can view either the *raw tree-sitter view* or the *parsed view*
```bash
# Print readable tree (named nodes only)
./bin/sg_parser_demo ../games/rock-paper-scissors.game --raw

# Print full tree (all nodes including punctuation, keywords, etc.)
./bin/sg_parser_demo ../games/rock-paper-scissors.game --raw-all
```

<!-- =================================================== -->
## Code Information

### Core Ideas
- `Value`
    - A `Value` can be **null**, **bool**, **int**, **double**, **string**, **list**, or **map**.
    - Use `isXxx()` to check the stored type, then `asXxx()` to read it.
    - This lets us parse arbitrary shapes without committing to heavy structs.
    ```cpp
    sg::Value v = ...;
    if (v.isMap()) {
        const auto& m = v.asMap();
        if (auto it = m.find("name"); it != m.end() && it->second.isString()) {
            std::cout << it->second.asString();
        }
    }
    ```
- `GameSpec`
    - Groups the major sections of a `.game`: `constants`, `variables`, `perPlayer`, `perAudience`.
    - Each section is a `Map` of `string -> Value`.
    ```cpp
    sg::GameSpec spec = sg::parseSpec(sourceText); // one call parses everything
    // Example: constants.weapons[0].name
    const auto& weapons = spec.constants.at("weapons").asList();
    std::cout << weapons[0].asMap().at("name").asString() << "\n";
    ```

### Access Examples
- Examples can be found in `tools/logic/src/print_helpers.cpp`
    
<!-- =================================================== -->

## Directory Information
```
logic/
├── include/
│    ├── Value.h
│    ├── Spec.h
│    ├── RuleParser.h
│    └── Parse.h
├── src/
│    ├── ParseConfig.cpp
│    ├── ParseRules.cpp
│    └── Parse.cpp
├── .gitignore
├── CMakeLists.txt
└── README.md
```