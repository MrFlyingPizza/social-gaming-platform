/**
 * Example demo on how to use GenericMessage with regards to the project
 * First, you will parse any incoming JSON into a GenericMessage to determine its type
 * Then you convert to the specific message type based on the determined type
 * using the internal converters (unimplemented for now)
 */

#include "GenericMessage.h"
#include "Message.h"
#include "MessageStubs.h"
#include <iostream>
#include <nlohmann/json.hpp>

using namespace networking;
using json = nlohmann::json;


void demonstrateMessageParsing() {
    std::cout << "=== Demo Start ===\n\n";
    
    // Example 1: Broadcast message
    {
        std::cout << "Example 1: BROADCAST message\n";
        json j;
        j["type"] = "BROADCAST";
        j["message"] = "Welcome to the game!";
        j["sender"] = "Server";
        
        std::string jsonStr = j.dump();
        std::cout << "Received JSON: " << jsonStr << "\n";
        
        try {
            GenericMessage generic = GenericMessage::fromJson(jsonStr);
            std::cout << "Parsed message type: " << messageTypeToString(generic.getType()) << "\n";
            
            if (generic.getType() == MessageType::BROADCAST) {
                std::cout << "This is a broadcast message\n";
                // In the future: BroadcastMessage msg = generic.toBroadcastMessage();
                // but that hasn't been implemented for now
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
        std::cout << "\n";
    }
    
    // Example 2: Choice input from client
    {
        std::cout << "Example 2: CHOICE_INPUT message\n";
        json j;
        j["type"] = "CHOICE_INPUT";
        j["playerId"] = 42;
        j["choice"] = "Rock";
        j["timeout"] = 1234567890;
        
        std::string jsonStr = j.dump();
        std::cout << "Received JSON: " << jsonStr << "\n";
        
        try {
            GenericMessage generic = GenericMessage::fromJson(jsonStr);
            std::cout << "Parsed message type: " << messageTypeToString(generic.getType()) << "\n";
            
            if (generic.getType() == MessageType::CHOICE_INPUT) {
                std::cout << "This is a choice input message\n";
                // In the future: ChoiceInput msg = generic.toChoiceInput();
                // but that hasn't been implemented for now
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
        std::cout << "\n";
    }
    
    // Example 3: Using integer type values
    {
        std::cout << "Example 3: Message with integer type field\n";
        json j;
        j["type"] = static_cast<int>(MessageType::TEXT_PROMPT);
        j["prompt"] = "Enter your name:";
        j["timeout"] = 30;
        
        std::string jsonStr = j.dump();
        std::cout << "Received JSON: " << jsonStr << "\n";
        
        try {
            GenericMessage generic = GenericMessage::fromJson(jsonStr);
            std::cout << "Parsed message type: " << messageTypeToString(generic.getType()) << "\n";
            
            if (generic.getType() == MessageType::TEXT_PROMPT) {
                std::cout << "This is a text prompt message\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
        std::cout << "\n";
    }
    
    // Example 4: Handling unknown message types
    {
        std::cout << "Example 4: Invalid message type\n";
        json j;
        j["type"] = "INVALID_TYPE";
        j["data"] = "Some data";
        
        std::string jsonStr = j.dump();
        std::cout << "Received JSON: " << jsonStr << "\n";
        
        try {
            GenericMessage generic = GenericMessage::fromJson(jsonStr);
            std::cout << "This should not print!\n";
        } catch (const MessageParseException& e) {
            std::cout << "Caught expected exception: " << e.what() << "\n";
        }
        std::cout << "\n";
    }
    
    // Example 5: Wrong type conversion attempt
    {
        std::cout << "Example 5: Attempting wrong type conversion\n";
        json j;
        j["type"] = "BROADCAST";
        j["message"] = "Hello";
        
        std::string jsonStr = j.dump();
        std::cout << "Received JSON: " << jsonStr << "\n";
        
        try {
            GenericMessage generic = GenericMessage::fromJson(jsonStr);
            std::cout << "Parsed as: " << messageTypeToString(generic.getType()) << "\n";
            std::cout << "Attempting to convert to CHOICE_INPUT (wrong type)...\n";
            
            // This should throw an exception
            generic.toChoiceInput();
            
            std::cout << "This should not print!\n";
        } catch (const MessageTypeException& e) {
            std::cout << "Caught expected exception: " << e.what() << "\n";
        }
        std::cout << "\n";
    }
        
    std::cout << "=== Demo End ===\n";
}

int main() {
    demonstrateMessageParsing();
    return 0;
}
