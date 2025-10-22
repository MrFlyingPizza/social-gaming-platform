# Game Structure
How to create a `.game` file that meets the requirements set by the parser
<!-- ======================================================================== -->
## Introduction
- A `.game` files defines all the rules, configuration, and logic for a custom game in the **Social Gaming Platform**
- Each `.game` file uses a structured DSL parsed by the [Tree-Sitter SocialGaming](https://github.com/nsumner/tree-sitter-socialgaming/blob/main/queries/highlights.scm) grammar, and includes six top-level sections:
```
configuration {
  name: ""
  player range: (0, 0)
  audience: false
  setup: { ... }
}
constants { ... }
variables { ... }
per-player { ... }
per-audience { ... }
rules { ... }
```
- Every section is optional, but configuration and rules are required for a functional game
<!-- ======================================================================== -->
## General Syntax Rules
- **Identifiers**: Must start with a letter or underscore, followed by letters, numbers, or underscores
    - Example: `max_rounds`, `_secretValue`
- **Strings**: Must use double quotes -> `prompt: "The number of rounds to play"`.
- **Lists**: Written as `[item1, item2, item3]`
- **Maps & Objects**: Written as `{ key1: "value1", key2: int_value }`
    - Commas between entries are required
    - For example, visit [section specifics](#section-specifics)
- **Booleans**: Must be lowercase `true` or `false`
- **Numbers**: Can be integers or decimals
    - Example: `3`, `10.5`
- **Comments**: `// Single-line comment` supported anywhere

### Common Pitfalls
- If the parser shows unexpected values or does not show every value expected
    - inspect the `.game` file that is being parsed, ensure formatting is correct
    - **common issue** was not using commas `,` between attributes within a top-level token

<!-- ======================================================================== -->
## Section Specifics 
- [Configuration](#1-configuration)
- [Constants](#2-constants)
- [Variables](#3-variables)
- [Per-Player](#4-per-player)
- [Per-Audience](#5-per-audience)
- [Rules](#6-rules)

### 1. Configuration
- Defines game metadata and setup parameters that the game engine uses to initialize the session.

| Key             | Type         | Description                                                                               |
| --------------- | ------------ | ----------------------------------------------------------------------------------------- |
| `name:`         | `string`     | The name of the game.                                                                     |
| `player range:` | `(int, int)` | Minimum and maximum number of players.                                                    |
| `audience:`     | `boolean`    | Whether audience participation is allowed.                                                |
| `setup:`        | `{...}`      | Collection of `setup_rule` definitions (each rule defines a player-configurable setting). |

#### Setup Rule Fields
Each `setup_rule` block has:
- `kind`: – one of boolean, integer, string, enum, multiple-choice, json, question-answer
- `prompt`: – string shown to the user
- `range`: – `(min, max)` for numeric kinds
- `default`: – default value (any valid expression)
- `choices`: – list of possible values (for enum or multiple-choice kinds only)
    - entries inside `choices:` must be separated by commas. 
    - Without commas, the grammar will throw an ERROR and parsing will fail.

**Example**
```
configuration {
  name: "Config Coverage: All Setup Kinds"
  player range: (1, 16)
  audience: true

  setup: {
    // BOOLEAN - with default
    allow_powerups {
      kind: boolean
      prompt: "Enable power-ups?"
      default: true
    }

    // INTEGER - with range + default
    max_rounds {
      kind: integer
      prompt: "Maximum number of rounds"
      range: (1, 50)
      default: 10
    }

    // INTEGER - with range only (no default)
    min_players_needed {
      kind: integer
      prompt: "Minimum players required to start"
      range: (1, 16)
    }

    // STRING - with default
    welcome_message {
      kind: string
      prompt: "Welcome message to display"
      default: "Welcome to the arena!"
    }

    // STRING - no default
    team_name_prefix {
      kind: string
      prompt: "Prefix for team names"
    }

    // ENUM - choices + default
    game_mode {
      kind: enum
      prompt: "Select a game mode"
      choices: {
        quick:    "Short and punchy",
        standard: "Balanced default",
        marathon: "Long strategic session"
      }
      default: standard
    }

    // MULTIPLE-CHOICE - choices + list default
    map_rotation {
      kind: multiple-choice
      prompt: "Choose which maps to include"
      choices: {
        forest:   "Forest Glade",
        desert:   "Desert Ruins",
        tundra:   "Frozen Tundra",
        volcano:  "Molten Core"
      }
      // default is a list literal of identifiers (valid expression)
      default: [forest, tundra]
    }

    // QUESTION-ANSWER - with a string default (acts as a prefill/example)
    security_question {
      kind: question-answer
      prompt: "Set a security question for tiebreakers"
      default: "What is your favorite co-op move?"
    }

    // JSON - default as an object-shaped value_map (identifier keys only)
    advanced_settings {
      kind: json
      prompt: "Advanced JSON-like settings"
      default: {
        allowSkips: true,
        maxSkips: 2,
        timeouts: {
          turnSeconds: 30,
          roundSeconds: 300
        },
        tags: ["beta", "fun"]  // list literal is allowed in expressions
      }
    }
  }
}
```

### 2. Constants
Defines immutable game data or lookup tables available to rules
```
constants {
  weapons: [
    { name: "Rock",     beats: "Scissors" },
    { name: "Paper",    beats: "Rock" },
    { name: "Scissors", beats: "Paper" },
  ]
  colors: ["red", "blue", "green"]
}
```

### 3. Variables
- Defines mutable global variables whose values can change during gameplay
```
variables {
  round: 1,
  maxRounds: 10,
  gameOver: false
}
```

### 4. Per-Player
- Defines default per-player state variables (each player gets a copy)
```
per-player {
  score: 0,
  choice: null,
  name: ""
}
```

### 5. Per-Audience
- Defines default variables available to all audience members
```
per-audience {
  vote: "",
  confidence: 0.0
}
```

### 6. Rules
- Defines the logical flow of the game; what happens each round, on input, or on conditions
- You can loop rounds, branch on conditions, collect input, broadcast messages, mutate state, and compute winners

#### Control Flow
- For-loops over ranges or collections:
    ```
    for round in configuration.max_rounds.upfrom(1) { ... }
    for player in players { ... }
    for item in weapons { ... }
    ```
- Parallel loops (fanout prompts/inputs concurrently):
    ```
    parallel for player in players { ... }
    ```
- Pattern matches with guarded arms:
    ```
    match true {
        winners.size() = players.size() || winners.size() = 0 => { ... }
        true => { ... } // default case
    }
    ```

#### Messaging
- Send messages to everyone or specific scopes:
```
message all "Round {round}. Choose your weapon!";
message players "Good luck!";
message audience "Cheer for your favorites!";
```

#### Input
- Collect structured input with constraints:
```
input choice to player {
  prompt:  "{player.name}, choose your weapon!"
  choices: weapons.name        // list of allowed options
  target:  player.name         // where to persist/associate input
  timeout: 10                  // seconds
}
```

#### Collectinos & Helpers
- Common helpers you may see:
    - `collection.size()` - number of elements
    - `collection.elements` - iterate or transform participants
    - `collection.elements.<field>` - project a field
    - .`contains(x)` - membership
    - `.collect(item, predicate)` - filter & collect to a new set
    - `upfrom(n)` - numeric sequence starting at n
```
winners.size()
players.elements.weapon.contains("Rock")
extend winners with players.elements.collect(player, player.weapon = weapon.beats);
```

#### Mutation & Assignment
- Use `<-` to assign/update:
    - `winner.wins <- winner.wins + 1;`
-` discard X from Y;` removes items
    - `discard winners.size() from winners;`
- Emit final scoreboard on fields:
    - `scores ["wins"];`

#### Example
```
rules {
  for round in configuration.rounds.upfrom(1) {

    // Reset winners each round
    discard winners.size() from winners;

    // Broadcast round prompt
    message all "Round {round}. Choose your weapon!";

    // Collect choices in parallel
    parallel for player in players {
      input choice to player {
        prompt: "{player.name}, choose your weapon!"
        choices: weapons.name
        target: player.name
        timeout: 10
      }
    }

    // Compute winners: anyone whose weapon is not countered by anyone else
    for weapon in weapons {
      match !players.elements.weapon.contains(weapon.name) {
        true => {
          extend winners with players.elements.collect(player, player.weapon = weapon.beats);
        }
      }
    }

    // Announce outcome and update scores
    match true {
      winners.size() = players.size() || winners.size() = 0 => {
        message all "Tie game!";
      }
      true => {
        message all "Winners: {winners.elements.name}";
        for winner in winners {
          winner.wins <- winner.wins + 1;
        }
      }
    }
  }

  // Final scoreboard
  scores ["wins"];
}
```