#include "ats/AuthService.h"
#include "ats/Exceptions.h"
#include <algorithm>
#include <chrono>

namespace ats {
namespace {
std::string makeId(const std::string& prefix) {
    return prefix + "-" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
}
} // namespace

AuthService::AuthService(std::shared_ptr<JsonStore> store, std::shared_ptr<Logger> logger)
    : store_(std::move(store)), logger_(std::move(logger)) {}

User AuthService::registerUser(const std::string& username, const std::string& password, Role role) {
    ensureLoaded();
    if (username.size() < 3 || password.size() < 6) {
        throw AuthError("Username must be 3+ characters and password 6+ characters");
    }
    const auto exists = std::any_of(users_.begin(), users_.end(),
        [&](const User& user) { return user.username == username; });
    if (exists) {
        throw AuthError("Username already exists");
    }
    User user;
    user.id = makeId("USR");
    user.username = username;
    user.passwordSalt = hasher_.generateSalt();
    user.passwordHash = hasher_.hash(password, user.passwordSalt);
    user.role = role;
    users_.push_back(user);
    store_->saveUsers(users_);
    logger_->info("Registered user " + username);
    return user;
}

User AuthService::login(const std::string& username, const std::string& password) {
    ensureLoaded();
    const auto it = std::find_if(users_.begin(), users_.end(),
        [&](const User& user) { return user.username == username; });
    if (it == users_.end() || !hasher_.verify(password, it->passwordSalt, it->passwordHash)) {
        logger_->error("Invalid login for " + username);
        throw AuthError("Invalid username or password");
    }
    logger_->info("Login success for " + username);
    return *it;
}

std::optional<User> AuthService::findById(const std::string& id) {
    ensureLoaded();
    const auto it = std::find_if(users_.begin(), users_.end(),
        [&](const User& user) { return user.id == id; });
    if (it == users_.end()) return std::nullopt;
    return *it;
}

void AuthService::ensureLoaded() {
    if (!loaded_) {
        users_ = store_->loadUsers();
        loaded_ = true;
    }
}
} // namespace ats

