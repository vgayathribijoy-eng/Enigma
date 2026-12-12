#include "test_db_fixture.hpp"
#include "crypto.hpp"
#include "messaging.hpp"

TEST_CASE_METHOD(TestDb, "sending rules") {
    REQUIRE(initCrypto());
    REQUIRE(registerUser("alice", "password123") == RegisterResult::Success);
    REQUIRE(registerUser("bob", "password123") == RegisterResult::Success);
    CHECK_FALSE(startSession("alice", "wrong-password").has_value());
    auto alice = startSession("alice", "password123");
    REQUIRE(alice.has_value());

    CHECK(sendMessage(*alice, "bob", "  ") == SendResult::EmptyText);
    CHECK(sendMessage(*alice, "nobody", "hi") == SendResult::UnknownReceiver);
    CHECK(sendMessage(*alice, "bob", std::string(MAX_MESSAGE_LEN + 1, 'x')) == SendResult::TooLong);
    CHECK(dbGetInbox("bob").empty());

    REQUIRE(sendMessage(*alice, "bob", "hi") == SendResult::Success);
    auto chat = readChat(*alice, "bob");
    REQUIRE(chat.size() == 1);
    CHECK(chat[0].sender == "alice");
}