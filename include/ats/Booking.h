#ifndef ATS_BOOKING_H
#define ATS_BOOKING_H

#include "ats/Types.h"
#include <string>

namespace ats {

/** Represents a purchased or cancelled ticket. */
struct Booking {
    std::string id;
    std::string userId;
    std::string flightId;
    std::string seatNumber;
    double amountPaid{0.0};
    BookingStatus status{BookingStatus::Confirmed};
    std::string receiptId;
};

} // namespace ats

#endif

