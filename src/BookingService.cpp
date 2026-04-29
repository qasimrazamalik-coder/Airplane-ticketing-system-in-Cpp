#include "ats/BookingService.h"
#include "ats/Exceptions.h"
#include <algorithm>
#include <chrono>
#include <sstream>

namespace ats {
namespace {
std::string makeId(const std::string& prefix) {
    return prefix + "-" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
}
} // namespace

BookingService::BookingService(std::shared_ptr<JsonStore> store, std::shared_ptr<Logger> logger,
                               std::shared_ptr<FlightService> flights)
    : store_(std::move(store)), logger_(std::move(logger)), flights_(std::move(flights)) {}

Booking BookingService::book(const std::string& userId, const std::string& flightId) {
    ensureLoaded();
    const auto flight = flights_->findById(flightId);
    if (!flight) throw BookingError("Flight not found");
    if (flight->availableSeats() <= 0) throw BookingError("Flight is sold out");

    const double amount = pricing_.calculate(*flight);
    const Receipt receipt = payments_.charge(userId, amount);
    if (!receipt.approved) throw BookingError(receipt.message);

    flights_->reserveSeat(flightId);
    const auto updatedFlight = flights_->findById(flightId).value();
    Booking booking;
    booking.id = makeId("BKG");
    booking.userId = userId;
    booking.flightId = flightId;
    booking.seatNumber = nextSeat(updatedFlight);
    booking.amountPaid = receipt.amount;
    booking.status = BookingStatus::Confirmed;
    booking.receiptId = receipt.id;
    bookings_.push_back(booking);
    persist();
    logger_->info("Booked ticket " + booking.id);
    return booking;
}

void BookingService::cancel(const std::string& bookingId, const std::string& userId) {
    ensureLoaded();
    auto it = std::find_if(bookings_.begin(), bookings_.end(), [&](const Booking& booking) {
        return booking.id == bookingId && booking.userId == userId;
    });
    if (it == bookings_.end()) throw BookingError("Booking not found");
    if (it->status == BookingStatus::Cancelled) throw BookingError("Booking is already cancelled");
    it->status = BookingStatus::Cancelled;
    flights_->releaseSeat(it->flightId);
    persist();
    logger_->info("Cancelled booking " + bookingId);
}

Booking BookingService::modify(const std::string& bookingId, const std::string& userId,
                               const std::string& newFlightId) {
    ensureLoaded();
    auto it = std::find_if(bookings_.begin(), bookings_.end(), [&](const Booking& booking) {
        return booking.id == bookingId && booking.userId == userId;
    });
    if (it == bookings_.end()) throw BookingError("Booking not found");
    if (it->status == BookingStatus::Cancelled) throw BookingError("Cannot modify cancelled booking");
    const auto newFlight = flights_->findById(newFlightId);
    if (!newFlight) throw BookingError("New flight not found");
    if (newFlight->availableSeats() <= 0) throw BookingError("New flight is sold out");

    flights_->releaseSeat(it->flightId);
    flights_->reserveSeat(newFlightId);
    const auto updatedFlight = flights_->findById(newFlightId).value();
    it->flightId = newFlightId;
    it->seatNumber = nextSeat(updatedFlight);
    it->amountPaid = pricing_.calculate(updatedFlight);
    it->receiptId = payments_.charge(userId, it->amountPaid).id;
    persist();
    logger_->info("Modified booking " + bookingId);
    return *it;
}

std::vector<Booking> BookingService::history(const std::string& userId) {
    ensureLoaded();
    std::vector<Booking> result;
    std::copy_if(bookings_.begin(), bookings_.end(), std::back_inserter(result),
        [&](const Booking& booking) { return booking.userId == userId; });
    return result;
}

void BookingService::ensureLoaded() {
    if (!loaded_) {
        bookings_ = store_->loadBookings();
        loaded_ = true;
    }
}

void BookingService::persist() {
    store_->saveBookings(bookings_);
}

std::string BookingService::nextSeat(const Flight& flight) const {
    const int seatIndex = flight.bookedSeats;
    const char row = static_cast<char>('A' + ((seatIndex - 1) % 6));
    return std::to_string((seatIndex - 1) / 6 + 1) + row;
}

} // namespace ats

