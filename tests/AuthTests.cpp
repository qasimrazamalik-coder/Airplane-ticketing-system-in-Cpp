#include "TestSupport.h"
#include "ats/Exceptions.h"
#include <gtest/gtest.h>

TEST(AuthService, RegistersAndAuthenticatesHashedUser) {
    auto services = ats::test::makeServices("auth_ok");
    auto user = services.auth->registerUser("alice", "secret1", ats::Role::Customer);

    EXPECT_FALSE(user.passwordHash.empty());
    EXPECT_NE(user.passwordHash, "secret1");
    EXPECT_EQ(services.auth->login("alice", "secret1").id, user.id);
}

TEST(AuthService, RejectsDuplicateAndInvalidLogin) {
    auto services = ats::test::makeServices("auth_errors");
    services.auth->registerUser("alice", "secret1", ats::Role::Customer);

    EXPECT_THROW(services.auth->registerUser("alice", "secret1", ats::Role::Customer), ats::AuthError);
    EXPECT_THROW(services.auth->login("alice", "wrong"), ats::AuthError);
}

