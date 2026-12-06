#pragma once
#include <string>
std::string passwrd_encryption(std::string password);
std::string verify_password(std::string hashed_password,std::string password);
