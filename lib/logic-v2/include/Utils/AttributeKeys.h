#pragma once

// Define string constants for commonly used attribute keys
namespace sg::attribute_keys {

//* ====== CONTROL STRUCTURES ======
// For loop attributes
inline constexpr const char* Var = "var";
inline constexpr const char* Iterable = "iterable";

// While loop attributes
inline constexpr const char* Condition = "condition";

// Match statement attributes
inline constexpr const char* Pattern = "pattern";
inline constexpr const char* Cases = "cases";
inline constexpr const char* Case = "case";

// Parallel constructs
inline constexpr const char* Body = "body";
inline constexpr const char* Statements = "statements";

//* ====== LIST OPERATIONS ======
// Extend
inline constexpr const char* List = "list";
inline constexpr const char* Elements = "elements";
inline constexpr const char* Extension = "extension";

// Reverse, Shuffle
inline constexpr const char* Target = "target";

// Sort
inline constexpr const char* Key = "key";
inline constexpr const char* By = "by";

// Deal
inline constexpr const char* Count = "count";
inline constexpr const char* To = "to";
inline constexpr const char* From = "from";
inline constexpr const char* Players = "players";

// Discard
inline constexpr const char* Amount = "amount";

//* ====== TIMING ======
inline constexpr const char* Duration = "duration";
inline constexpr const char* Mode = "mode";
inline constexpr const char* FlagVar = "flagvar";
inline constexpr const char* AtMost = "at_most";
inline constexpr const char* Exactly = "exactly";
inline constexpr const char* In = "in";

//* ====== HUMAN INPUT (All 4 variants) ======
// Common input attributes
inline constexpr const char* Kind = "kind";
inline constexpr const char* Prompt = "prompt";
inline constexpr const char* Timeout = "timeout";
inline constexpr const char* Player = "player";
inline constexpr const char* Recipient = "recipient";

// Input Choice
inline constexpr const char* Choices = "choices";

// Input Text
inline constexpr const char* Text = "text";

// Input Range
inline constexpr const char* Range = "range";
inline constexpr const char* Min = "min";
inline constexpr const char* Max = "max";
inline constexpr const char* Minimum = "minimum";
inline constexpr const char* Maximum = "maximum";

// Input Vote
inline constexpr const char* Vote = "vote";
inline constexpr const char* Candidates = "candidates";

//* ====== OUTPUT ======
// Message
inline constexpr const char* Message = "message";
inline constexpr const char* Content = "content";
inline constexpr const char* Recipients = "recipients";
inline constexpr const char* All = "all";

// Scores
inline constexpr const char* Scores = "scores";
inline constexpr const char* Keys = "keys";
inline constexpr const char* Attributes = "attributes";

//* ====== EXPRESSIONS ======
// Assignment
inline constexpr const char* Left = "left";
inline constexpr const char* Right = "right";
inline constexpr const char* Value = "value";
inline constexpr const char* Variable = "variable";

// Arithmetic operations
inline constexpr const char* Operator = "operator";
inline constexpr const char* Operand = "operand";
inline constexpr const char* LeftOperand = "left_operand";
inline constexpr const char* RightOperand = "right_operand";

// List/Map expressions
inline constexpr const char* ListExpr = "list_expr";
inline constexpr const char* MapExpr = "map_expr";
inline constexpr const char* Literal = "literal";
inline constexpr const char* ValueMap = "value_map";
inline constexpr const char* Block = "block";

//* ====== LIST ATTRIBUTES & OPERATIONS ======
// List attribute accessors
inline constexpr const char* Size = "size";
inline constexpr const char* Contains = "contains";
inline constexpr const char* Collect = "collect";
inline constexpr const char* Filter = "filter";
inline constexpr const char* Element = "element";
inline constexpr const char* Predicate = "predicate";

// Numerical attributes
inline constexpr const char* UpFrom = "upfrom";
inline constexpr const char* DownFrom = "downfrom";
inline constexpr const char* Start = "start";

//* ====== CONFIGURATION & GAME STATE ======
// Configuration section
inline constexpr const char* Name = "name";
inline constexpr const char* PlayerRange = "player_range";
inline constexpr const char* Audience = "audience";
inline constexpr const char* Setup = "setup";
inline constexpr const char* Configuration = "configuration";

// Setup configuration kinds
inline constexpr const char* Integer = "integer";
inline constexpr const char* Boolean = "boolean";
inline constexpr const char* String = "string";
inline constexpr const char* Enum = "enum";
inline constexpr const char* QuestionAnswer = "question_answer";
inline constexpr const char* MultipleChoice = "multiple_choice";
inline constexpr const char* Json = "json";
inline constexpr const char* Default = "default";
inline constexpr const char* Number = "number";

// State sections
inline constexpr const char* Constants = "constants";
inline constexpr const char* Variables = "variables";
inline constexpr const char* PerPlayer = "per_player";
inline constexpr const char* PerAudience = "per_audience";
inline constexpr const char* Rules = "rules";

//* ====== COMMON IDENTIFIERS ======
inline constexpr const char* Identifier = "identifier";
inline constexpr const char* Type = "type";
inline constexpr const char* Expression = "expression";

//* ====== FIELD ACCESS & NAVIGATION ======
inline constexpr const char* Field = "field";
inline constexpr const char* Property = "property";
inline constexpr const char* Index = "index";
inline constexpr const char* Slice = "slice";

//* ====== BOOLEAN/LOGICAL OPERATIONS ======
inline constexpr const char* And = "and";
inline constexpr const char* Or = "or";
inline constexpr const char* Not = "not";
inline constexpr const char* Equals = "equals";
inline constexpr const char* NotEquals = "not_equals";
inline constexpr const char* LessThan = "less_than";
inline constexpr const char* GreaterThan = "greater_than";
inline constexpr const char* LessOrEqual = "less_or_equal";
inline constexpr const char* GreaterOrEqual = "greater_or_equal";

// STRING OPERATIONS
inline constexpr const char* StringText = "string_text";
inline constexpr const char* StringLiteral = "string_literal";
inline constexpr const char* Interpolation = "interpolation";
inline constexpr const char* Concatenation = "concatenation";

//* ====== RULE TYPES ======
// Control structures
inline constexpr const char* ForLoop = "for";
inline constexpr const char* WhileLoop = "while";
inline constexpr const char* ParallelFor = "parallel_for";
inline constexpr const char* InParallel = "in_parallel";
inline constexpr const char* Match = "match";

// List operations
inline constexpr const char* Extend = "extend";
inline constexpr const char* Reverse = "reverse";
inline constexpr const char* Shuffle = "shuffle";
inline constexpr const char* Sort = "sort";
inline constexpr const char* Deal = "deal";
inline constexpr const char* Discard = "discard";

// Timing
inline constexpr const char* Timer = "timer";
inline constexpr const char* TimeFor = "time_for";

// Input types
inline constexpr const char* Input = "input";
inline constexpr const char* InputChoice = "input_choice";
inline constexpr const char* InputText = "input_text";
inline constexpr const char* InputRange = "input_range";
inline constexpr const char* InputVote = "input_vote";

// Output types
inline constexpr const char* MessageRule = "message";
inline constexpr const char* ScoresRule = "scores";

// Assignment
inline constexpr const char* Assignment = "assignment";
inline constexpr const char* Assign = "assign";

}  // namespace sg::attribute_keys