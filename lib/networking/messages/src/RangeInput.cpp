#include "RangeInput.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

RangeInput::RangeInput(int value)
    : value_(value) {}

RangeInput RangeInput::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::RANGE_INPUT);

    // parse mandatory `value` field
    int value = MessageParser::parseRequiredInt(j, "value");

    return RangeInput(value);
}

std::string RangeInput::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::RANGE_INPUT);
    j["value"] = value_;
    return j.dump();
}

}  // namespace networking
