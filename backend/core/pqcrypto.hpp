#ifndef PQCRYPTO_HPP
#define PQCRYPTO_HPP
#include <optional>
#include <string>
#include "crypto.hpp"

// X-Wing (ML-KEM768 + X25519) key pair
KeyPair generateKemKeyPair();

// a random key shared by two users for one login session
std::string newSessionKey();

// Locks the session key so only the owner of kemPublicKey can open it.
// context is "sender\nreceiver".
std::optional<std::string> wrapSessionKey(const std::string& sessionKey, const std::string& kemPublicKey,
                                          const std::string& mySecretKey, const std::string& peerPublicKey,
                                          const std::string& context);
std::optional<std::string> unwrapSessionKey(const std::string& wrapped, const std::string& myKemSecretKey,
                                            const std::string& mySecretKey, const std::string& peerPublicKey,
                                            const std::string& context);

// message encryption with the session key
std::optional<std::string> encryptWithKey(const std::string& plain, const std::string& key);
std::optional<std::string> decryptWithKey(const std::string& stored, const std::string& key);
#endif