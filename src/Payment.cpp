#include "ats/Payment.h"
#include <chrono>
#include <sstream>

namespace ats {

Receipt PaymentEngine::charge(const std::string& userId, double amount) const {
    if (userId.empty() || amount <= 0.0) {
        return {"", amount, false, "Payment rejected"};
    }
    const auto ticks = std::chrono::system_clock::now().time_since_epoch().count();
    std::ostringstream id;
    id << "RCPT-" << ticks;
    return {id.str(), amount, true, "Payment approved"};
}

} // namespace ats

