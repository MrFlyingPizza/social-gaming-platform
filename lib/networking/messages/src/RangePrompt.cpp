#include "RangePrompt.h"
#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

RangePrompt::RangePrompt(std::string prompt, int min, int max, int timeout)
    : prompt_(std::move(prompt)), min_(min), max_(max), timeout_(timeout) {}

RangePrompt RangePrompt::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::RANGE_PROMPT);

    // parse mandatory `prompt` field
    std::string prompt = MessageParser::parseRequiredString(j, "prompt");

    // parse mandatory `min` field
    int min = MessageParser::parseRequiredInt(j, "min");

    // parse mandatory `max` field
    int max = MessageParser::parseRequiredInt(j, "max");

    // parse optional `timeout` field
    int timeout = MessageParser::parseOptionalInt(j, "timeout", -1);

    return RangePrompt(std::move(prompt), min, max, timeout);
}

std::string RangePrompt::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::RANGE_PROMPT);
    j["prompt"] = prompt_;
    j["min"] = min_;
    j["max"] = max_;
    
    if (timeout_ != -1) {
        j["timeout"] = timeout_;
    }
    
    return j.dump();
}

}  // namespace networking
