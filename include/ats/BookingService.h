#ifndef ATS_BOOKING_SERVICE_H
#define ATS_BOOKING_SERVICE_H

#include "ats/Booking.h"
#include "ats/FlightService.h"
#include "ats/JsonStore.h"
#include "ats/Logger.h"
#include "ats/Payment.h"
#include "ats/PricingCalculator.h"
#include <memory>
#include <vector>

namespace ats {

/** Coordinates ticket booking, cancellation, modification, and receipts. */
class BookingService {
public:
    BookingService(std::shared_ptr<JsonStore> store, std::shared_ptr<Logger> logger,
                   std::shared_ptr<FlightService> flights);
    Booking book(const std::string& userId, const std::string& flightId);
    void cancel(const std::string& bookingId, const std::string& userId);
    Booking modify(const std::string& bookingId, const std::string& userId, const std::string& newFlightId);
    std::vector<Booking> history(const std::string& userId);

private:
    void ensureLoaded();
    void persist();
    std::string nextSeat(const Flight& flight) const;
    std::shared_ptr<JsonStore> store_;
    std::shared_ptr<Logger> logger_;
    std::shared_ptr<FlightService> flights_;
    PricingCalculator pricing_;
    PaymentEngine payments_;
    bool loaded_{false};
    std::vector<Booking> bookings_;
};

} // namespace ats

#endif
