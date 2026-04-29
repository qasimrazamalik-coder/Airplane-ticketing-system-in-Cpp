#ifndef ATS_USER_H
#define ATS_USER_H

#include "ats/Types.h"
#include <string>

namespace ats {

/** Represents an authenticated system account. */
struct User {
    std::string id;
    std::string username;
    std::string passwordSalt;
    std::string passwordHash;
    Role role{Role::Customer};
};

} // namespace ats

#endif

