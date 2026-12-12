#ifndef AUTH_HPP
#define AUTH_HPP
#include <optional>
#include <utility>
#include <string>

enum class LoginResult { Success, InvalidCredentials };
enum class RegisterResult { Success, UsernameTaken, InvalidInput, InvalidUsername, WeakPassword, Error };

LoginResult loginUser(const std::string& username, const std::string& password);
RegisterResult registerUser(const std::string& username, const std::string& password);
// Proof that someone logged in. Only startSession can create one.
class Session {
public:
    const std::string& username() const { return username_; }

private:
    explicit Session(std::string username) : username_(std::move(username)) {}
    std::string username_;

    friend std::optional<Session> startSession(const std::string& username,
                                               const std::string& password);
};

// returns a session only if the username and password are correct
std::optional<Session> startSession(const std::string& username,
                                    const std::string& password);
#endif