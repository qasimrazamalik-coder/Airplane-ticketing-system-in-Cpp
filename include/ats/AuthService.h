#ifndef ATS_AUTH_SERVICE_H
#define ATS_AUTH_SERVICE_H

#include "ats/JsonStore.h"
#include "ats/Logger.h"
#include "ats/PasswordHasher.h"
#include "ats/User.h"
#include <memory>
#include <optional>
#include <vector>

namespace ats {

/** Handles user registration, login, and lazy user persistence. */
class AuthService {
public:
    AuthService(std::shared_ptr<JsonStore> store, std::shared_ptr<Logger> logger);
    User registerUser(const std::string& username, const std::string& password, Role role);
    User login(const std::string& username, const std::string& password);
    std::optional<User> findById(const std::string& id);

private:
    void ensureLoaded();
    std::shared_ptr<JsonStore> store_;
    std::shared_ptr<Logger> logger_;
    PasswordHasher hasher_;
    bool loaded_{false};
    std::vector<User> users_;
};

} // namespace ats

#endif
