#include "test_db_fixture.hpp"

TEST_CASE_METHOD(TestDb, "user functions") {
    CHECK(dbAddUser("alice", "hash"));
    CHECK_FALSE(dbAddUser("alice", "other"));
    CHECK(dbUserExists("alice"));
    CHECK_FALSE(dbUserExists("bob"));
    CHECK(dbGetPasswordHash("alice") == "hash");
    CHECK(dbGetPasswordHash("bob").empty());

    int id = 0;
    std::string hash;
    CHECK(dbGetUserRow("alice", id, hash));
    CHECK(hash == "hash");
    CHECK_FALSE(dbGetUserRow("bob", id, hash));
}

TEST_CASE_METHOD(TestDb, "message functions") {
    REQUIRE(dbSaveMessage("alice", "bob", "one"));
    REQUIRE(dbSaveMessage("bob", "alice", "two"));
    REQUIRE(dbSaveMessage("carol", "bob", "three"));

    auto inbox = dbGetInbox("bob");
    REQUIRE(inbox.size() == 2);
    CHECK(inbox[0].text == "one");
    CHECK(inbox[1].text == "three");

    auto chat = dbGetConversation("alice", "bob");
    REQUIRE(chat.size() == 2);
    CHECK(chat[0].text == "one");
    CHECK(chat[1].text == "two");
}

TEST_CASE("closed database") {
    REQUIRE(connectDB(":memory:"));
    closeDB();
    CHECK_FALSE(dbAddUser("alice", "hash"));
    CHECK_FALSE(dbSaveMessage("alice", "bob", "hi"));
    CHECK(dbGetInbox("bob").empty());
}