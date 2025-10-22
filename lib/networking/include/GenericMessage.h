#ifndef NETWORKING_GENERIC_MESSAGE_H
#define NETWORKING_GENERIC_MESSAGE_H

#include "Message.h"
#include <string>
#include <string_view>
#include <stdexcept>

namespace networking {

// Forward declarations for specific message types
class ChoicePrompt;
class ChoiceInput;
class TextPrompt;
class TextInput;
class RangePrompt;
class RangeInput;
class BroadcastMessage;
class ScoreMessage;

/**
 *  This excception is thrown when there is a problem with parsing the JSON file
 */
class MessageParseException : public std::runtime_error {
public:
    explicit MessageParseException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * This exception is thrown when attempting to convert a GenericMessage to the wrong type
 */
class MessageTypeException : public std::runtime_error {
public:
    explicit MessageTypeException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * The generic object for messages as specified 
 * in Github Issues: Implement Messages and Parsing JSON #16
 * 
 * This class provides a generic wrapper for all message types. When a message
 * is received over the network, it should first be parsed into a GenericMessage
 * to determine its type. Then it can be converted to the specific message type
 * using the appropriate conversion method.
 * 
 * Usage example:
 *   std::string json = ....;
 *   GenericMessage generic = GenericMessage::fromJson(json);
 *   
 *   switch(generic.getType()) {
 *       case MessageType::CHOICE_INPUT:
 *           ChoiceInput msg = generic.toChoiceInput();
 *           handleChoiceInput(msg);
 *           break;
 *       // ... handle other types
 *   }
 */
class GenericMessage : public Message {
public:
    /**
     * Parse a JSON string into a GenericMessage
     * and returns a GenericMessage object with type determined.
     * It throws MessageParseException if JSON is invalid or missing required fields.
     */
    static GenericMessage fromJson(std::string_view json);
    
    /**
     * Get the MessageType enum value (implements Message interface)
     */
    MessageType getType() const override { return type_; }
    
    /**
     * Get the MessageSender enum value (implements Message interface)
     */
    MessageSender getSender() const override { return sender_; }

    /**
     * Returns the original JSON string (implements Message interface)
     */
    std::string toJson() const override { return rawJson_; }
    
    /**
     * Get the original JSON string (same as toJson(), kept for backward compatibility)
     */
    const std::string& getRawJson() const { return rawJson_; }
    

    // Methods to convert GenericMessage to specific types
    // Each will throw MessageTypeException if the type doesn't match
    
    BroadcastMessage toBroadcastMessage() const;
    
    ScoreMessage toScoreMessage() const;
    
    ChoicePrompt toChoicePrompt() const;
    
    ChoiceInput toChoiceInput() const;
    
    TextPrompt toTextPrompt() const;
 
    TextInput toTextInput() const;
 
    RangePrompt toRangePrompt() const;

    RangeInput toRangeInput() const;

private:
    /**
     * Private constructor that uses fromJson() to create instances
     */
    GenericMessage(MessageType type, MessageSender sender, std::string rawJson)
        : type_(type), sender_(sender), rawJson_(std::move(rawJson)) {}
    
    MessageType type_;
    MessageSender sender_;
    std::string rawJson_;
};

}  // namespace networking

#endif  // NETWORKING_GENERIC_MESSAGE_H
