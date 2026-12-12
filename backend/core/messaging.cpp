#include "messaging.hpp"

//to send a message to the user
SendResult sendMessage(const Session& session, const std::string& receiver,
                       const std::string& text) {
    if (text.find_first_not_of(" \t\r\n\v\f") == std::string::npos) {
        return SendResult::EmptyText; // nothing, or only whitespace
    }
    if (text.size() > MAX_MESSAGE_LEN) {
        return SendResult::TooLong;
    }
    if (!dbUserExists(receiver)) {
        return SendResult::UnknownReceiver;
    }
    if (!dbSaveMessage(session.username(), receiver, text)) {
        return SendResult::Error;
    }
    return SendResult::Success;
}
//for reading the messages
std::vector<Message> readInbox(const Session& session) {
    return dbGetInbox(session.username());
} 

//for reading the messages on the current chat
std::vector<Message> readChat(const Session& session, const std::string& other) {
    return dbGetConversation(session.username(), other);
}
