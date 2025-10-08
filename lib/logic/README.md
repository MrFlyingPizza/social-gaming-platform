# Logic - Tree Parser
Implementation of the `Logic` portion of the Social Gaming Platform

## Table of Contents
- [Development Information](#development-information)
- [Code Information](#code-information)
  - [Core Ideas](#core-ideas)
  - [Access Examples](#access-examples)
- [Directory Information](#directory-information)
  - [/games](#games)
  - [/include](#include)
  - [/src](#src)

<!-- =================================================== -->

## Development Information
- Development information found in root `README.md`
- In `demo.cpp` you can view either the *raw tree-sitter view* or the *parsed view*
```bash
# Print readable tree (named nodes only)
./bin/sg_demo ../games/rock-paper-scissors.game --raw

# Print full tree (all nodes including punctuation, keywords, etc.)
./bin/sg_demo ../games/rock-paper-scissors.game --raw-all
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
- List all Constants
    ```cpp
    for (auto& [k, v] : spec.constants) {
        std::cout << "const " << k << " = ";
        if (v.isString())  std::cout << v.asString();
        else if (v.isInt())    std::cout << v.asInt();
        else if (v.isDouble()) std::cout << v.asDouble();
        else if (v.isBool())   std::cout << (v.asBool() ? "true" : "false");
        else if (v.isList())   std::cout << "list[" << v.asList().size() << "]";
        else if (v.isMap())    std::cout << "map{"  << v.asMap().size()  << "}";
    }
    ```
- Safe *dot-path* lookup
    ```cpp
    // getPath(spec.constants, "weapons[0].name") -> const Value*
    if (const sg::Value* v = getPath(spec.constants, "weapons[0].name")) {
        if (v->isString()) std::cout << v->asString() << "\n";
    }
    ```
- Variables / per-player / per-audience follow the same pattern:
    ```cpp
    for (auto& [k, v] : spec.variables) { /* ... */ }
    for (auto& [k, v] : spec.perPlayer)  { /* ... */ }
    for (auto& [k, v] : spec.perAudience){ /* ... */ }
    ```

<!-- =================================================== -->

## Directory Information
```
logic/
├── include/
│    ├── Value.h
│    ├── Spec.h
│    └── Parse.h
├── src/
│   └── Parse.cpp
├── .gitignore
├── CMakeLists.txt
└── README.md
```

### /games
- `/rock-paper-scissors.game`: rock-paper-scissors game configuration file

### /include
- `/Parse.h`: parsing API, callers hand in source text and get a `GameSpec` back
- `/Spec.h`: top-level container for parsed values (game spec)
- `/Value.h`: generic data model for parsed values

### /src
- `/demo.cpp`: CLI demo to parse a `.game` file and print sample lookups
- `/Parse.cpp`: Tree-sitter → Value conversion (expressions, maps, lists, numbers...)