#ifndef MESSAGING_HPP
#define MESSAGING_HPP
#include <cstddef>
#include <string>
#include <vector>
#include "auth.hpp"
#include "database.hpp"

constexpr std::size_t MAX_MESSAGE_LEN = 1000; // these are in bytes

enum class SendResult { Success, EmptyText, TooLong, UnknownReceiver, Error };

SendResult sendMessage(const Session& session, const std::string& receiver,
                       const std::string& text);
std::vector<Message> readInbox(const Session& session);
std::vector<Message> readChat(const Session& session, const std::string& other);
#endif