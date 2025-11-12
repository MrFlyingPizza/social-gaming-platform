#include "ChoicePrompt.h"
#include "GenericMessage.h"
#include "MessageParser.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace networking {

ChoicePrompt::ChoicePrompt(std::string prompt, std::vector<std::string> choices, int timeout)
    : prompt_(std::move(prompt)), choices_(std::move(choices)), timeout_(timeout) {}

ChoicePrompt ChoicePrompt::fromJson(std::string_view jsonStr) {
    // validate and parse if JSON is valid
    json j = MessageParser::validateAndParse(jsonStr);

    // check for type
    MessageParser::parseAndValidateType(j, MessageType::CHOICE_PROMPT);

    // parse mandatory `prompt` field
    std::string prompt = MessageParser::parseRequiredString(j, "prompt");

    // parse mandatory `choices` array field
    std::vector<std::string> choices;
    json choicesArray = MessageParser::parseRequiredArray(j, "choices");
    
    for (const auto& choice : choicesArray) {
        if (!choice.is_string()) {
            throw MessageParseException("All elements in 'choices' array must be strings");
        }
        choices.push_back(choice.get<std::string>());
    }

    // parse optional `timeout` field
    int timeout = MessageParser::parseOptionalInt(j, "timeout", -1);

    return ChoicePrompt(std::move(prompt), std::move(choices), timeout);
}

std::string ChoicePrompt::toJson() const {
    json j;
    j["type"] = messageTypeToString(MessageType::CHOICE_PROMPT);
    j["prompt"] = prompt_;
    
    json choicesArray = json::array();
    for (const auto& choice : choices_) {
        choicesArray.push_back(choice);
    }
    j["choices"] = choicesArray;
    
    if (timeout_ != -1) {
        j["timeout"] = timeout_;
    }
    
    return j.dump();
}

}  // namespace networking
