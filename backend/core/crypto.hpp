#ifndef CRYPTO_HPP
#define CRYPTO_HPP
#include <optional>
#include <string>

bool initCrypto();
std::string hashPassword(const std::string& password);
bool verifyPassword(const std::string& hashed_password, const std::string& password);

// keys are raw bytes; anything meant for storage is hex text
struct KeyPair {
    std::string publicKey;
    std::string secretKey;
};
KeyPair generateKeyPair();

std::string lockSecretKey(const std::string& secretKey, const std::string& password);
std::optional<std::string> unlockSecretKey(const std::string& locked, const std::string& password);

std::string toHex(const std::string& bytes);
std::optional<std::string> fromHex(const std::string& hex);
#endif