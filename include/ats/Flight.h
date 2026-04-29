#ifndef ATS_FLIGHT_H
#define ATS_FLIGHT_H

#include "ats/Types.h"
#include <string>

namespace ats {

/** Represents a scheduled flight and its seat inventory. */
struct Flight {
    std::string id;
    std::string origin;
    std::string destination;
    std::string date;
    CabinClass cabinClass{CabinClass::Economy};
    int totalSeats{0};
    int bookedSeats{0};
    double baseFare{0.0};

    /** Returns remaining seats that may still be booked. */
    int availableSeats() const { return totalSeats - bookedSeats; }
};

} // namespace ats

#endif

