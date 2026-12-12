#include "pqcrypto.hpp"
#include <sodium.h>

// lockSecretKey expects 32-byte keys, which X-Wing secret keys are
static_assert(crypto_kem_SECRETKEYBYTES == crypto_box_SECRETKEYBYTES, "key size changed");

static const unsigned char* in(const std::string& s) {
    return reinterpret_cast<const unsigned char*>(s.data());
}
static unsigned char* out(std::string& s) {
    return reinterpret_cast<unsigned char*>(&s[0]);
}

KeyPair generateKemKeyPair() {
    KeyPair pair{std::string(crypto_kem_PUBLICKEYBYTES, '\0'), std::string(crypto_kem_SECRETKEYBYTES, '\0')};
    crypto_kem_keypair(out(pair.publicKey), out(pair.secretKey));
    return pair;
}

std::string newSessionKey() {
    std::string key(crypto_secretbox_KEYBYTES, '\0');
    randombytes_buf(&key[0], key.size());
    return key;
}

std::optional<std::string> encryptWithKey(const std::string& plain, const std::string& key) {
    if (key.size() != crypto_secretbox_KEYBYTES) return std::nullopt;

    std::string nonce(crypto_secretbox_NONCEBYTES, '\0');
    randombytes_buf(&nonce[0], nonce.size()); // new for every message
    std::string cipher(crypto_secretbox_MACBYTES + plain.size(), '\0');
    crypto_secretbox_easy(out(cipher), in(plain), plain.size(), in(nonce), in(key));
    return toHex(nonce + cipher);
}

std::optional<std::string> decryptWithKey(const std::string& stored, const std::string& key) {
    auto raw = fromHex(stored);
    if (key.size() != crypto_secretbox_KEYBYTES || !raw ||
        raw->size() < crypto_secretbox_NONCEBYTES + crypto_secretbox_MACBYTES) {
        return std::nullopt;
    }
    std::string nonce = raw->substr(0, crypto_secretbox_NONCEBYTES);
    std::string cipher = raw->substr(crypto_secretbox_NONCEBYTES);
    std::string plain(cipher.size() - crypto_secretbox_MACBYTES, '\0');
    if (crypto_secretbox_open_easy(out(plain), in(cipher), cipher.size(), in(nonce), in(key)) != 0) {
        return std::nullopt;
    }
    return plain;
}

// Mixes the post-quantum secret with the X25519 secret of the two users.
// The first keeps the key private, the second shows who sent it.
static std::optional<std::string> wrappingKey(const std::string& kemSecret, const std::string& mySecretKey,
                                              const std::string& peerPublicKey, const std::string& context) {
    if (mySecretKey.size() != crypto_box_SECRETKEYBYTES ||
        peerPublicKey.size() != crypto_box_PUBLICKEYBYTES) {
        return std::nullopt;
    }
    std::string pairSecret(crypto_box_BEFORENMBYTES, '\0');
    if (crypto_box_beforenm(out(pairSecret), in(peerPublicKey), in(mySecretKey)) != 0) {
        return std::nullopt;
    }
    std::string input = kemSecret + pairSecret + context;
    std::string key(crypto_secretbox_KEYBYTES, '\0');
    crypto_generichash(out(key), key.size(), in(input), input.size(), nullptr, 0);
    sodium_memzero(&input[0], input.size());
    sodium_memzero(&pairSecret[0], pairSecret.size());
    return key;
}

// stored as hex of: KEM ciphertext, followed by the locked session key
std::optional<std::string> wrapSessionKey(const std::string& sessionKey, const std::string& kemPublicKey,
                                          const std::string& mySecretKey, const std::string& peerPublicKey,
                                          const std::string& context) {
    if (kemPublicKey.size() != crypto_kem_PUBLICKEYBYTES) return std::nullopt;

    // encapsulate: gives a secret, plus a ciphertext only the private key can turn back into it
    std::string kemCipher(crypto_kem_CIPHERTEXTBYTES, '\0');
    std::string kemSecret(crypto_kem_SHAREDSECRETBYTES, '\0');
    if (crypto_kem_enc(out(kemCipher), out(kemSecret), in(kemPublicKey)) != 0) return std::nullopt;

    auto key = wrappingKey(kemSecret, mySecretKey, peerPublicKey, context);
    sodium_memzero(&kemSecret[0], kemSecret.size());
    if (!key) return std::nullopt;

    auto locked = encryptWithKey(sessionKey, *key);
    sodium_memzero(&(*key)[0], key->size());
    if (!locked) return std::nullopt;
    return toHex(kemCipher) + *locked;
}

std::optional<std::string> unwrapSessionKey(const std::string& wrapped, const std::string& myKemSecretKey,
                                            const std::string& mySecretKey, const std::string& peerPublicKey,
                                            const std::string& context) {
    const std::size_t kemHexLen = crypto_kem_CIPHERTEXTBYTES * 2;
    if (myKemSecretKey.size() != crypto_kem_SECRETKEYBYTES || wrapped.size() <= kemHexLen) {
        return std::nullopt;
    }
    auto kemCipher = fromHex(wrapped.substr(0, kemHexLen));
    if (!kemCipher) return std::nullopt;

    // decapsulate: recovers the same secret with the private key
    std::string kemSecret(crypto_kem_SHAREDSECRETBYTES, '\0');
    if (crypto_kem_dec(out(kemSecret), in(*kemCipher), in(myKemSecretKey)) != 0) return std::nullopt;

    auto key = wrappingKey(kemSecret, mySecretKey, peerPublicKey, context);
    sodium_memzero(&kemSecret[0], kemSecret.size());
    if (!key) return std::nullopt;

    auto sessionKey = decryptWithKey(wrapped.substr(kemHexLen), *key);
    sodium_memzero(&(*key)[0], key->size());
    return sessionKey;
}