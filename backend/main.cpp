#include <iostream>
#include "core/auth.hpp"
#include <sodium.h>

int main(){
    if(sodium_init() < 0 ){
        return 1;
    }
    std::string password = "rexyiscool256#456";
    std::string hash = passwrd_encryption(password);
    std::cout << "Hash = " << hash << '\n';
    std::string result1 = verify_password(hash,"rexyiscool256#456");
    std::cout << "Password 1 : " << result1 << '\n';
    std::string result2 = verify_password(hash,"rexyisc256#456");
    std::cout << "Password 2 :" << result2 << '\n';
}

