#ifndef ATS_CONSOLE_UI_H
#define ATS_CONSOLE_UI_H

#include "ats/AuthService.h"
#include "ats/BookingService.h"
#include "ats/FlightService.h"
#include <memory>

namespace ats {

/** Interactive console interface for admins and customers. */
class ConsoleUI {
public:
    ConsoleUI(std::shared_ptr<AuthService> auth, std::shared_ptr<FlightService> flights,
              std::shared_ptr<BookingService> bookings);
    void run();

private:
    void adminMenu(const User& user);
    void userMenu(const User& user);
    void addFlight();
    void listFlights();
    void searchFlights();
    void bookFlight(const User& user);
    void cancelBooking(const User& user);
    void modifyBooking(const User& user);
    void bookingHistory(const User& user);

    std::shared_ptr<AuthService> auth_;
    std::shared_ptr<FlightService> flights_;
    std::shared_ptr<BookingService> bookings_;
};

} // namespace ats

#endif
