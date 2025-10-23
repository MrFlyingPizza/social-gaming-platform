#ifndef NETWORKING_BROADCAST_MESSAGE_H
#define NETWORKING_BROADCAST_MESSAGE_H

#include "Message.h"
#include <string>
#include <string_view>

namespace networking {

/**
 * BroadcastMessage represents a text message broadcast.
 * 
 * Can be sent:
 *   - From server to all clients (typical use case)
 *   - From client to server (requesting broadcast to all other players)
 * 
 * JSON format:
 * {
 *   "type": "BROADCAST",
 *   "sender": "SERVER" or "CLIENT",
 *   "message": "The broadcast text"
 * }
 */
class BroadcastMessage : public Message {
public:
    BroadcastMessage(MessageSender sender, std::string message);
    
    /**
     * Parse a JSON string into a BroadcastMessage
     * Throws MessageParseException if JSON is invalid or missing required fields
     */
    static BroadcastMessage fromJson(std::string_view json);
    
    /**
     * Implements Message interface. Gives a JSON representation of the data structure
     */
    std::string toJson() const override;
    
    MessageType getType() const override { return MessageType::BROADCAST; }
    
    MessageSender getSender() const override { return sender_; }
    
    /**
     * Get the broadcast message text
     */
    const std::string& getMessage() const { return message_; }

private:
    MessageSender sender_;
    std::string message_;
};

}  // namespace networking

#endif  // NETWORKING_BROADCAST_MESSAGE_H