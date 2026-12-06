#include <iostream>
#include <sqlite3.h>
int main(){
    sqlite3* db;
    if (sqlite3_open("database/enigma_test.db", &db) != SQLITE_OK) { // this opens the database
        std::cerr << "Database connection failed: "
                  << sqlite3_errmsg(db) << '\n';
        sqlite3_close(db);
        return 1;
    }
    const char* sql = R"( 
       CREATE TABLE IF NOT EXISTS users(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username TEXT UNIQUE NOT NULL,
            password_hash TEXT NOT NULL,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )"; // Createa login table to store the user data only 
    // we do not store the password but we can store the hashed passwords
    char* error = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &error) != SQLITE_OK) {
        std::cerr << "Table creation failed: " << error << '\n';
        sqlite3_free(error);
    } else {
        std::cout << "Users table created successfully!\n";
    }

    sqlite3_close(db);

    return 0;
}