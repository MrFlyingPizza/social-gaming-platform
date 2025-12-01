#pragma once

#include <string>

namespace networking {


/**
 * This enum specifies the type of messages that will be used. It was initially specified in Issue #16.
 * Add more types as needed later
 */
enum class MessageType {
    // Server to Client messages
    TEXT_MESSAGE,   // Server sends text message to client(s)
    SCORE,          // Server sends game scores to client(s)
    CHOICE_PROMPT,  // Server requests client to make a choice
    TEXT_PROMPT,    // Server requests client to enter text
    RANGE_PROMPT,   // Server requests client to select a number from a range

    // Client to Server messages
    CHOICE_INPUT,  // Client sends choice selection to server
    TEXT_INPUT,    // Client sends text input to server
    RANGE_INPUT,   // Client sends range selection to server

    // Connection messages
    CREATE_GAME,    // Client creates a new game (and joins it automatically if successful)
    JOIN_GAME,      // Client joins a game with a game ID 
    JOINED_GAME,    // Server confirms client joined or created a game

    UNKNOWN  // For error handling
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

};

/**
 * Function that converts a MessageType enum into it's string representation
 */
std::string messageTypeToString(MessageType type);

/**
 * Function that takes in a string and converts it into an enum MessageType
 */
MessageType stringToMessageType(const std::string& str);

}  // namespace networking

