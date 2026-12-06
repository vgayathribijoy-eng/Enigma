#include <sodium.h>
#include <iostream>

std::string passwrd_encryption(std::string password) {
    char hashed_password[crypto_pwhash_STRBYTES];
    if (crypto_pwhash_str(  // will generate salt automatically 
        hashed_password,
        password.c_str(),
        password.size(),
        crypto_pwhash_OPSLIMIT_INTERACTIVE, // controls how much processing wrk is needed
        crypto_pwhash_MEMLIMIT_INTERACTIVE  // controls how much RAM is needed
    ) != 0) {
        throw std::runtime_error("Hashing failed");
    }
    return std::string(hashed_password);
}

std::string verify_password(  // for checking if the hashed password is eqaul to the entred password
    std::string hashed_password,
    std::string password
) {
    if (crypto_pwhash_str_verify( // fucntion to check if the new hash is = to old one
        hashed_password.c_str(),
        password.c_str(),
        password.size()
    ) == 0) {
        return "Login successful";
    }
    return "Invalid password";
}

std::string getPasswordHash(std::string usr){ // to get the hashed password from the database
    return "test";
}

std::sting loginUser(std::string usr,std::string password){
    std::string hash = getPasswordHash(usr);
    if (stored_hash.empty()) {
        return "User not found";
    }
    return verify_password(hash,password); // returns string 
}

std::string registerUser(std::string usr,std::string password){
    std::string hash = passwrd_encryption(password);
    }