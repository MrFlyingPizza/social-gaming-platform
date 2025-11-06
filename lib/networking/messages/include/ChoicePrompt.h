#ifndef NETWORKING_CHOICE_PROMPT_H
#define NETWORKING_CHOICE_PROMPT_H

#include "Message.h"
#include <string>
#include <string_view>
#include <vector>

namespace networking {

/**
 * ChoicePrompt represents a server request for a client to make a choice selection.
 * This is sent from server to client. Note that for convenience, all choices are 
 * of type std::string. If other types are needed, convert them from the receiver's
 * side
 * 
 * JSON format:
 * {
 *   "type": "CHOICE_PROMPT",
 *   "prompt": "Choose your weapon!",
 *   "choices": ["Rock", "Paper", "Scissors"],
 *   "timeout": 10
 * }
 * 
 * timeout is optional.
 */
class ChoicePrompt : public Message {
public:
    ChoicePrompt(std::string prompt, std::vector<std::string> choices, int timeout = -1);
    
    static ChoicePrompt fromJson(std::string_view json);

    std::string toJson() const override;
    
    MessageType getType() const override { return MessageType::CHOICE_PROMPT; }

    const std::string& getPrompt() const { return prompt_; }
    
    const std::vector<std::string>& getChoices() const { return choices_; }
    

    // Get the timeout in seconds. Returns -1 if no timeout was specified.
    int getTimeout() const { return timeout_; }

private:
    std::string prompt_;
    std::vector<std::string> choices_;
    int timeout_;  // -1 means no timeout
};

}  // namespace networking

#endif  // NETWORKING_CHOICE_PROMPT_H
