#ifndef NETWORKING_MESSAGE_STUBS_H
#define NETWORKING_MESSAGE_STUBS_H

#include <string>

namespace networking {

// Temporary stub classes for message types that haven't been implemented yet
// These will be replaced with full implementations in separate files

class BroadcastMessage {
  public:
    BroadcastMessage() = default;
};

class ScoreMessage {
  public:
    ScoreMessage() = default;
};

class ChoicePrompt {
  public:
    ChoicePrompt() = default;
};

class ChoiceInput {
  public:
    ChoiceInput() = default;
};

class TextPrompt {
  public:
    TextPrompt() = default;
};

class TextInput {
  public:
    TextInput() = default;
};

class RangePrompt {
  public:
    RangePrompt() = default;
};

class RangeInput {
  public:
    RangeInput() = default;
};

}  // namespace networking

#endif  // NETWORKING_MESSAGE_STUBS_H
