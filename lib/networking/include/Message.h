#ifndef NETWORKING_MESSAGE_H
#define NETWORKING_MESSAGE_H

#include <string>

namespace networking {

/**
 * Enum to specify the sender of a message
 */
enum class MessageSender {
    CLIENT,    // Message sent from client to server
    SERVER,    // Message sent from server to client
    UNKNOWN    // For error handling
};

/**
 * This enum specifies the type of messages that will be used. It was initially specified in Issue #16.
 * Add more types as needed later
 */
enum class MessageType {
    // Server to Client messages
    BROADCAST,       // Server sends text message to client(s)
    SCORE,          // Server sends game scores to client(s)
    CHOICE_PROMPT,  // Server requests client to make a choice
    TEXT_PROMPT,    // Server requests client to enter text
    RANGE_PROMPT,   // Server requests client to select a number from a range
    
    // Client to Server messages
    CHOICE_INPUT,   // Client sends choice selection to server
    TEXT_INPUT,     // Client sends text input to server
    RANGE_INPUT,    // Client sends range selection to server
    
    UNKNOWN         // For error handling
};

/**
 * All specific message types should inherit from this interface.
 * This allows polymorphic sending of messages without knowing their specific type.
 */
class Message {
public:
    virtual ~Message() = default;
    
    /**
     * Returns a JSON string representation of the message
     */
    virtual std::string toJson() const = 0;
    
    /**
     * Gets the MessageType of the object
     */
    virtual MessageType getType() const = 0;

    /**
     * Gets the MessageSender of the object
     */
    virtual MessageSender getSender() const = 0;
};

/**
 * Function that converts a MessageType enum into it's string representation
 */
std::string messageTypeToString(MessageType type);

/**
 * Function that takes in a string and converts it into an enum MessageType
 */
MessageType stringToMessageType(const std::string& str);

/**
 * Function that converts a MessageSender enum into its string representation
 */
std::string messageSenderToString(MessageSender sender);

/**
 * Function that takes in a string and converts it into an enum MessageSender
 */
MessageSender stringToMessageSender(const std::string& str);

}  // namespace networking

#endif  // NETWORKING_MESSAGE_H
