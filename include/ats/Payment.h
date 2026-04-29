#ifndef ATS_PAYMENT_H
#define ATS_PAYMENT_H

#include <string>

namespace ats {

/** Payment result returned by the mock payment engine. */
struct Receipt {
    std::string id;
    double amount{0.0};
    bool approved{false};
    std::string message;
};

/** Simulates payment authorization without external APIs. */
class PaymentEngine {
public:
    Receipt charge(const std::string& userId, double amount) const;
};

} // namespace ats

#endif

