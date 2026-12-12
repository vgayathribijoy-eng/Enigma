// these are alll for testing the modules not the main code 


#include "auth.hpp"
#include "crypto.hpp"
#include "database.hpp"
#include "messaging.hpp"
#include <cstdlib>
#include <iostream>
#include <string>

// prints a prompt and reads one full line
static std::string ask(const std::string& label) {
    std::cout << label;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

// stops a message from sending escape codes to the terminal
static std::string printable(const std::string& text) {
    std::string out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        unsigned char c = text[i];
        unsigned char next = i + 1 < text.size() ? text[i + 1] : 0;
        if (c == 0xC2 && next >= 0x80 && next <= 0x9F) { out += '?'; ++i; }
        else if ((c < 0x20 && c != '\t') || c == 0x7F) out += '?';
        else out += static_cast<char>(c);
    }
    return out;
}

static void showMessages(const std::vector<Message>& messages) {
    if (messages.empty()) {
        std::cout << "No messages\n";
        return;
    }
    for (const Message& m : messages) {
        std::cout << "[" << m.sent_at << " UTC] " << m.sender << " -> "
                  << m.receiver << ": " << printable(m.text) << "\n";
    }
}

static void doRegister() {
    std::string user = ask("Username: ");
    std::string pass = ask("Password: ");

    switch (registerUser(user, pass)) {
        case RegisterResult::Success:
            std::cout << "\nRegistered!\n";
            break;
        case RegisterResult::UsernameTaken: std::cout << "Username alrdy there try a new one \n"; break;
        case RegisterResult::InvalidUsername:
            std::cout << "Username must be 3-32 characters: letters, digits, '_', '.' or '-'\n";
            break;
        case RegisterResult::WeakPassword:
            std::cout << "Password must be at least 8 characters\n";
            break;
        case RegisterResult::InvalidInput:  std::cout << "Invalid input\n"; break;
        case RegisterResult::Error:         std::cout << "you messed up somewhere\n"; break;
    }
}

static void doSend(const Session& session) {
    std::string to = ask("To: ");
    std::string text = ask("Message: ");
    if (!std::cin) return;

    switch (sendMessage(session, to, text)) {
        case SendResult::Success:         std::cout << "Sent!\n"; break;
        case SendResult::EmptyText:       std::cout << "Message cannot be empty\n"; break;
        case SendResult::TooLong:
            std::cout << "Message is too long (max " << MAX_MESSAGE_LEN << " bytes)\n";
            break;
        case SendResult::UnknownReceiver: std::cout << "No such user\n"; break;
        case SendResult::Error:           std::cout << "Could not send\n"; break;
    }
}

// menu shown after login
static void userMenu(const Session& session) {
    while (std::cin) {
        std::cout << "\n===== " << session.username() << " =====\n"
                  << "1. Send message\n"
                  << "2. Inbox\n"
                  << "3. Chat with a user\n"
                  << "0. Logout\n";
        std::string choice = ask("Choose: ");

        if      (choice == "1") doSend(session);
        else if (choice == "2") showMessages(readInbox(session));
        else if (choice == "3") showMessages(readChat(session, ask("Chat with: ")));
        else if (choice == "0") break;
        else if (std::cin) std::cout << "Invalid choice\n";
    }
}

static void doLogin() {
    std::string user = ask("Username: ");
    std::string pass = ask("Password: ");

    if (auto session = startSession(user, pass)) {
        std::cout << "Login successful !!!!!!!!!\n";
        userMenu(*session);
    } else {
        std::cout << "Invalid username or password\n";
    }
}

int main() {
    if (!initCrypto()) { std::cerr << "libsodium init failed\n"; return 1; }
    const char* env = std::getenv("LATTICE_DB_PATH");
    std::string dbPath = env ? env : "database/tester/enigma_test.db";
    if (!connectDB(dbPath)) return 1;

    while (std::cin) {
        std::cout << "\n===== MENU =====\n"
                  << "1. Register\n"
                  << "2. Login\n"
                  << "0. Exit\n";
        std::string choice = ask("Choose: ");

        if      (choice == "1") doRegister();
        else if (choice == "2") doLogin();
        else if (choice == "0") break;
        else if (std::cin) std::cout << "Invalid choice\n";
    }

    closeDB();
    std::cout << "Adios AMigossss!\n";
}