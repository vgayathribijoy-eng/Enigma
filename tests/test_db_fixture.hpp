#pragma once
#include <catch2/catch_test_macros.hpp>
#include "database.hpp"

// a fresh in-memory database for each test
struct TestDb {
    TestDb() { REQUIRE(connectDB(":memory:")); }
    ~TestDb() { closeDB(); }
};