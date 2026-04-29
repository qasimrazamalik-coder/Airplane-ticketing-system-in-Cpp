#ifndef ATS_PASSWORD_HASHER_H
#define ATS_PASSWORD_HASHER_H

#include <string>

namespace ats {

/** Deterministic salted password hasher; stores no plaintext passwords. */
class PasswordHasher {
public:
    std::string generateSalt() const;
    std::string hash(const std::string& password, const std::string& salt) const;
    bool verify(const std::string& password, const std::string& salt, const std::string& expectedHash) const;
};

} // namespace ats

#endif

