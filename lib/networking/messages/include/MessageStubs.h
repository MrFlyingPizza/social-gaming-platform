#ifndef NETWORKING_MESSAGE_STUBS_H
#define NETWORKING_MESSAGE_STUBS_H

#include <string>

namespace networking {

// Temporary stub classes for message types that haven't been implemented yet
// These will be replaced with full implementations in separate files

class ChoiceInput {
  public:
    ChoiceInput() = default;
};

class TextInput {
  public:
    TextInput() = default;
};

class RangeInput {
  public:
    RangeInput() = default;
};

}  // namespace networking

#endif  // NETWORKING_MESSAGE_STUBS_H
