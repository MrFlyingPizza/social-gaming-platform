#include "TextPrompt.h"
#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

TextPrompt::TextPrompt(std::string prompt, int timeout)
    : prompt_(std::move(prompt)), timeout_(timeout) {}

TextPrompt TextPrompt::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::TEXT_PROMPT);

    // parse mandatory `prompt` field
    std::string prompt = MessageParser::parseRequiredString(j, "prompt");

    // parse optional `timeout` field
    int timeout = MessageParser::parseOptionalInt(j, "timeout", -1);

    return TextPrompt(std::move(prompt), timeout);
}

std::string TextPrompt::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::TEXT_PROMPT);
    j["prompt"] = prompt_;
    
    if (timeout_ != -1) {
        j["timeout"] = timeout_;
    }
    
    return j.dump();
}

}  // namespace networking
