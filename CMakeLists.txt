cmake_minimum_required(VERSION 3.16)
project(Lattice CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium>=1.0.22)
find_package(SQLite3 REQUIRED)

if(TARGET SQLite3::SQLite3)
    set(SQLITE_TARGET SQLite3::SQLite3)
else()
    set(SQLITE_TARGET SQLite::SQLite3)
endif()

add_library(core
    backend/core/auth.cpp
    backend/core/crypto.cpp
    backend/core/pqcrypto.cpp
    backend/core/messaging.cpp
    database/tester/database.cpp)
target_include_directories(core PUBLIC backend/core database/tester)
target_link_libraries(core PUBLIC PkgConfig::SODIUM ${SQLITE_TARGET})

add_executable(lattice backend/main.cpp)
target_link_libraries(lattice PRIVATE core)

include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1)
FetchContent_MakeAvailable(Catch2)

add_executable(lattice_tests
    tests/test_auth.cpp
    tests/test_database.cpp
    tests/test_messaging.cpp)
target_link_libraries(lattice_tests PRIVATE core Catch2::Catch2WithMain)