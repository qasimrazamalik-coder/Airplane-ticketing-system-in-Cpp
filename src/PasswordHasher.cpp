#include "ats/PasswordHasher.h"
#include <chrono>
#include <iomanip>
#include <random>
#include <sstream>

namespace ats {
namespace {
std::string hex64(std::uint64_t value) {
    std::ostringstream out;
    out << std::hex << std::setw(16) << std::setfill('0') << value;
    return out.str();
}

std::uint64_t fnv1a(const std::string& text) {
    std::uint64_t hash = 14695981039346656037ull;
    for (unsigned char c : text) {
        hash ^= c;
        hash *= 1099511628211ull;
    }
    return hash;
}
} // namespace

std::string PasswordHasher::generateSalt() const {
    std::random_device rd;
    std::mt19937_64 gen(rd() ^ static_cast<unsigned>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count()));
    return hex64(gen());
}

std::string PasswordHasher::hash(const std::string& password, const std::string& salt) const {
    std::string material = salt + ":" + password;
    for (int i = 0; i < 20000; ++i) {
        material = hex64(fnv1a(material + salt));
    }
    return material;
}

bool PasswordHasher::verify(const std::string& password, const std::string& salt,
                            const std::string& expectedHash) const {
    return hash(password, salt) == expectedHash;
}
} // namespace ats

