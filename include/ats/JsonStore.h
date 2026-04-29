#ifndef ATS_JSON_STORE_H
#define ATS_JSON_STORE_H

#include "ats/Booking.h"
#include "ats/Flight.h"
#include "ats/User.h"
#include <filesystem>
#include <vector>

namespace ats {

/** Minimal JSON-lines persistence layer for users, flights, and bookings. */
class JsonStore {
public:
    explicit JsonStore(std::filesystem::path dataDirectory);

    std::vector<User> loadUsers() const;
    std::vector<Flight> loadFlights() const;
    std::vector<Booking> loadBookings() const;

    void saveUsers(const std::vector<User>& users) const;
    void saveFlights(const std::vector<Flight>& flights) const;
    void saveBookings(const std::vector<Booking>& bookings) const;

private:
    std::filesystem::path dataDirectory_;
    std::filesystem::path usersPath() const;
    std::filesystem::path flightsPath() const;
    std::filesystem::path bookingsPath() const;
};

} // namespace ats

#endif
