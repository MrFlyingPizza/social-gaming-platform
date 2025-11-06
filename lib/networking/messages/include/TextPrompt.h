#ifndef NETWORKING_TEXT_PROMPT_H
#define NETWORKING_TEXT_PROMPT_H

#include "Message.h"
#include <string>
#include <string_view>

namespace networking {

/**
 * TextPrompt represents a server request for a client to enter text.
 * This is sent from server to client.
 * 
 * JSON format:
 * {
 *   "type": "TEXT_PROMPT",
 *   "prompt": "Enter your name:",
 *   "timeout": 30
 * }
 * 
 * timeout is optional.
 */
class TextPrompt : public Message {
public:
    TextPrompt(std::string prompt, int timeout = -1);
    
    static TextPrompt fromJson(std::string_view json);

    std::string toJson() const override;
    
    MessageType getType() const override { return MessageType::TEXT_PROMPT; }

    const std::string& getPrompt() const { return prompt_; }

    // Get the timeout in seconds. Returns -1 if no timeout was specified.
    int getTimeout() const { return timeout_; }

private:
    std::string prompt_;
    int timeout_;  // -1 means no timeout
};

}  // namespace networking

#endif  // NETWORKING_TEXT_PROMPT_H
