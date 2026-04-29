#include "ats/ConsoleUI.h"
#include "ats/Exceptions.h"
#include <iostream>
#include <limits>

namespace ats {
namespace {
int readInt(const std::string& prompt) {
    int value{};
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number. " << prompt;
    }
    return value;
}

double readDouble(const std::string& prompt) {
    double value{};
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid amount. " << prompt;
    }
    return value;
}

std::string readText(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::cin >> value;
    return value;
}

CabinClass readCabin() {
    const int choice = readInt("Class 1=Economy 2=Business 3=First: ");
    if (choice == 2) return CabinClass::Business;
    if (choice == 3) return CabinClass::First;
    return CabinClass::Economy;
}

void printFlight(const Flight& flight) {
    std::cout << flight.id << " | " << flight.origin << " -> " << flight.destination
              << " | " << flight.date << " | " << toString(flight.cabinClass)
              << " | seats " << flight.availableSeats() << "/" << flight.totalSeats
              << " | base $" << flight.baseFare << '\n';
}
} // namespace

ConsoleUI::ConsoleUI(std::shared_ptr<AuthService> auth, std::shared_ptr<FlightService> flights,
                     std::shared_ptr<BookingService> bookings)
    : auth_(std::move(auth)), flights_(std::move(flights)), bookings_(std::move(bookings)) {}

void ConsoleUI::run() {
    while (true) {
        try {
            std::cout << "\nAirplane Ticketing System\n1. Login\n2. Register\n3. Exit\n";
            const int choice = readInt("Choice: ");
            if (choice == 3) return;
            const std::string username = readText("Username: ");
            const std::string password = readText("Password: ");
            User user = choice == 1
                ? auth_->login(username, password)
                : auth_->registerUser(username, password, Role::Customer);
            user.role == Role::Admin ? adminMenu(user) : userMenu(user);
        } catch (const AppError& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void ConsoleUI::adminMenu(const User&) {
    while (true) {
        std::cout << "\nAdmin\n1. Add flight\n2. List flights\n3. Remove flight\n4. Reports\n5. Logout\n";
        const int choice = readInt("Choice: ");
        try {
            if (choice == 1) addFlight();
            else if (choice == 2) listFlights();
            else if (choice == 3) flights_->removeFlight(readText("Flight ID: "));
            else if (choice == 4) std::cout << "Total flights: " << flights_->all().size() << '\n';
            else if (choice == 5) return;
        } catch (const AppError& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void ConsoleUI::userMenu(const User& user) {
    while (true) {
        std::cout << "\nUser\n1. Search flights\n2. Book ticket\n3. Cancel booking\n4. Modify booking\n5. History\n6. Logout\n";
        const int choice = readInt("Choice: ");
        try {
            if (choice == 1) searchFlights();
            else if (choice == 2) bookFlight(user);
            else if (choice == 3) cancelBooking(user);
            else if (choice == 4) modifyBooking(user);
            else if (choice == 5) bookingHistory(user);
            else if (choice == 6) return;
        } catch (const AppError& ex) {
            std::cout << "Error: " << ex.what() << '\n';
        }
    }
}

void ConsoleUI::addFlight() {
    Flight flight;
    flight.origin = readText("Origin: ");
    flight.destination = readText("Destination: ");
    flight.date = readText("Date YYYY-MM-DD: ");
    flight.cabinClass = readCabin();
    flight.totalSeats = readInt("Total seats: ");
    flight.baseFare = readDouble("Base fare: ");
    const Flight saved = flights_->addFlight(flight);
    std::cout << "Added " << saved.id << '\n';
}

void ConsoleUI::listFlights() {
    const auto flights = flights_->all();
    if (flights.empty()) {
        std::cout << "No flights available.\n";
        return;
    }
    for (const auto& flight : flights) printFlight(flight);
}

void ConsoleUI::searchFlights() {
    const auto origin = readText("Origin or *: ");
    const auto destination = readText("Destination or *: ");
    const auto date = readText("Date YYYY-MM-DD or *: ");
    const auto cabin = readCabin();
    const auto results = flights_->search(origin == "*" ? "" : origin, destination == "*" ? "" : destination,
                                         date == "*" ? "" : date, cabin);
    if (results.empty()) {
        std::cout << "No matching flights found.\n";
        return;
    }
    for (const auto& flight : results) printFlight(flight);
}

void ConsoleUI::bookFlight(const User& user) {
    const Booking booking = bookings_->book(user.id, readText("Flight ID: "));
    std::cout << "Booked " << booking.id << " seat " << booking.seatNumber
              << " receipt " << booking.receiptId << " amount $" << booking.amountPaid << '\n';
}

void ConsoleUI::cancelBooking(const User& user) {
    bookings_->cancel(readText("Booking ID: "), user.id);
    std::cout << "Booking cancelled.\n";
}

void ConsoleUI::modifyBooking(const User& user) {
    const auto bookingId = readText("Booking ID: ");
    const auto flightId = readText("New flight ID: ");
    const Booking booking = bookings_->modify(bookingId, user.id, flightId);
    std::cout << "Updated booking " << booking.id << " new seat " << booking.seatNumber << '\n';
}

void ConsoleUI::bookingHistory(const User& user) {
    const auto history = bookings_->history(user.id);
    if (history.empty()) {
        std::cout << "No bookings yet.\n";
        return;
    }
    for (const auto& booking : history) {
        std::cout << booking.id << " | flight " << booking.flightId << " | seat " << booking.seatNumber
                  << " | $" << booking.amountPaid << " | " << toString(booking.status) << '\n';
    }
}

} // namespace ats

