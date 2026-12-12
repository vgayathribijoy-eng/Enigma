#include "auth.hpp"
#include "database.hpp"
#include "crypto.hpp"
#include "logger.hpp"
#include "database.hpp"
#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>

LoginResult loginUser(const std::string& username, const std::string& password) {
    // Dummy hash so an unknown user takes the same time as a real one.
    // Created on the first call of loginUser.
    static const std::string dummyHash = hashPassword("dummy-password");

    std::string stored = dbGetPasswordHash(username); // fetch hash from the database
    bool userExists = !stored.empty();
    bool ok = verifyPassword(userExists ? stored : dummyHash, password);

    if (userExists && ok) {
        logInfo("login succeeded");
        return LoginResult::Success;
    }
    logInfo("login failed");
    return LoginResult::InvalidCredentials;
}
// this is for sessions starting 0_0
std::optional<Session> startSession(const std::string& username,
                                    const std::string& password) {
    if (loginUser(username, password) != LoginResult::Success) {
        return std::nullopt;
    }
    return Session(username);
}

static constexpr std::size_t MIN_USERNAME_LEN = 3;
static constexpr std::size_t MAX_USERNAME_LEN = 32;
static constexpr std::size_t MIN_PASSWORD_LEN = 8;

// letters, digits, '_', '.', '-' only
static bool isValidUsername(const std::string& username) {
    if (username.size() < MIN_USERNAME_LEN || username.size() > MAX_USERNAME_LEN) {
        return false;
    }
    for (unsigned char c : username) {
        if (!(std::isalnum(c) || c == '_' || c == '.' || c == '-')) {
            return false;
        }
    }
    return true;
}

RegisterResult registerUser(const std::string& username, const std::string& password) {
    if (!isValidUsername(username)) {
        return RegisterResult::InvalidUsername;
    }
    if (password.size() < MIN_PASSWORD_LEN) {
        return RegisterResult::WeakPassword;
    }

    try {
        std::string hash = hashPassword(password);
        if (!dbAddUser(username, hash)) {
            logInfo("registration rejected by database");
            return RegisterResult::UsernameTaken; // only unique usernames
        }
        logInfo("user registered");
        return RegisterResult::Success;
    } catch (const std::exception& e) {
        logError(std::string("registration error: ") + e.what());
        return RegisterResult::Error;
    }
}