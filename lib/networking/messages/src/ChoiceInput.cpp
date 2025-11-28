#include "ChoiceInput.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

ChoiceInput::ChoiceInput(std::string choice)
    : choice_(std::move(choice)) {}

ChoiceInput ChoiceInput::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check if type is correct
    MessageParser::parseAndValidateType(j, MessageType::CHOICE_INPUT);

    // parse mandatory `choice` field
    std::string choice = MessageParser::parseRequiredString(j, "choice");

    return ChoiceInput(std::move(choice));
}

std::string ChoiceInput::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::CHOICE_INPUT);
    j["choice"] = choice_;
    return j.dump();
}

}  // namespace networking
