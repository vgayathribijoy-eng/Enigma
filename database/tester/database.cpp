#include <iostream>
#include <sqlite3.h>
sqlite3* db = nullptr; // nullptr means pointer not pointing any where (ie null)

bool connectDB() {
    if (sqlite3_open("database/tester/enigma_test.db", &db) != SQLITE_OK) {
        std::cerr << "Database connection failed\n";
        return false;
    }

    std::cout << "Database connected!\n";
    return true;
}
bool insertUser(const std::string& username,const std::string& password_hash){
    const char* sql = "insert into users(username,password_hash) values(?, ?);"
}