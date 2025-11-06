#ifndef NETWORKING_RANGE_PROMPT_H
#define NETWORKING_RANGE_PROMPT_H

#include "Message.h"
#include <string>
#include <string_view>

namespace networking {

/**
 * RangePrompt represents a server request for a client to select a number from a range.
 * This is sent from server to client. The range is assumed to be an int for now
 * 
 * JSON format:
 * {
 *   "type": "RANGE_PROMPT",
 *   "prompt": "Select a number from 1 to 10:",
 *   "min": 1,
 *   "max": 10,
 *   "timeout": 30
 * }
 * 
 * timeout is optional.
 */
class RangePrompt : public Message {
public:
    RangePrompt(std::string prompt, int min, int max, int timeout = -1);
    
    static RangePrompt fromJson(std::string_view json);
    
    std::string toJson() const override;
    
    MessageType getType() const override { return MessageType::RANGE_PROMPT; }
    
    const std::string& getPrompt() const { return prompt_; }
    
    int getMin() const { return min_; }

    int getMax() const { return max_; }
    
    // Get the timeout in seconds. Returns -1 if no timeout was specified.
    int getTimeout() const { return timeout_; }

private:
    std::string prompt_;
    int min_;
    int max_;
    int timeout_;  // -1 means no timeout
};

}  // namespace networking

#endif  // NETWORKING_RANGE_PROMPT_H
