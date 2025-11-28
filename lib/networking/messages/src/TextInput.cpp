#include "TextInput.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

TextInput::TextInput(std::string text)
    : text_(std::move(text)) {}

TextInput TextInput::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::TEXT_INPUT);

    // parse mandatory `text` field
    std::string text = MessageParser::parseRequiredString(j, "text");

    return TextInput(std::move(text));
}

std::string TextInput::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::TEXT_INPUT);
    j["text"] = text_;
    return j.dump();
}

}  // namespace networking
