#include "ats/FlightService.h"
#include "ats/Exceptions.h"
#include <algorithm>
#include <chrono>

namespace ats {
namespace {
std::string makeFlightId() {
    return "FLT-" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
}

bool matches(const std::string& expected, const std::string& actual) {
    return expected.empty() || expected == actual;
}
} // namespace

FlightService::FlightService(std::shared_ptr<JsonStore> store, std::shared_ptr<Logger> logger)
    : store_(std::move(store)), logger_(std::move(logger)) {}

Flight FlightService::addFlight(Flight flight) {
    ensureLoaded();
    if (flight.origin.empty() || flight.destination.empty() || flight.date.empty() ||
        flight.origin == flight.destination || flight.totalSeats <= 0 || flight.baseFare <= 0.0) {
        throw AppError("Invalid flight data");
    }
    flight.id = flight.id.empty() ? makeFlightId() : flight.id;
    flights_.push_back(flight);
    persist();
    logger_->info("Added flight " + flight.id);
    return flight;
}

void FlightService::removeFlight(const std::string& flightId) {
    ensureLoaded();
    const auto before = flights_.size();
    flights_.erase(std::remove_if(flights_.begin(), flights_.end(),
        [&](const Flight& flight) { return flight.id == flightId; }), flights_.end());
    if (flights_.size() == before) throw AppError("Flight not found");
    persist();
    logger_->info("Removed flight " + flightId);
}

void FlightService::updateFlight(const Flight& flight) {
    ensureLoaded();
    auto it = std::find_if(flights_.begin(), flights_.end(),
        [&](const Flight& item) { return item.id == flight.id; });
    if (it == flights_.end()) throw AppError("Flight not found");
    if (flight.totalSeats < flight.bookedSeats) throw AppError("Total seats cannot be below booked seats");
    *it = flight;
    persist();
    logger_->info("Updated flight " + flight.id);
}

std::optional<Flight> FlightService::findById(const std::string& flightId) {
    ensureLoaded();
    auto it = std::find_if(flights_.begin(), flights_.end(),
        [&](const Flight& flight) { return flight.id == flightId; });
    if (it == flights_.end()) return std::nullopt;
    return *it;
}

std::vector<Flight> FlightService::search(const std::string& origin, const std::string& destination,
                                          const std::string& date, std::optional<CabinClass> cabinClass) {
    ensureLoaded();
    std::vector<Flight> result;
    for (const auto& flight : flights_) {
        if (matches(origin, flight.origin) && matches(destination, flight.destination) &&
            matches(date, flight.date) && (!cabinClass || flight.cabinClass == *cabinClass)) {
            result.push_back(flight);
        }
    }
    return result;
}

std::vector<Flight> FlightService::all() {
    ensureLoaded();
    return flights_;
}

void FlightService::reserveSeat(const std::string& flightId) {
    ensureLoaded();
    auto it = std::find_if(flights_.begin(), flights_.end(),
        [&](const Flight& flight) { return flight.id == flightId; });
    if (it == flights_.end()) throw BookingError("Flight not found");
    if (it->availableSeats() <= 0) throw BookingError("Flight is sold out");
    ++it->bookedSeats;
    persist();
}

void FlightService::releaseSeat(const std::string& flightId) {
    ensureLoaded();
    auto it = std::find_if(flights_.begin(), flights_.end(),
        [&](const Flight& flight) { return flight.id == flightId; });
    if (it != flights_.end() && it->bookedSeats > 0) {
        --it->bookedSeats;
        persist();
    }
}

void FlightService::ensureLoaded() {
    if (!loaded_) {
        flights_ = store_->loadFlights();
        loaded_ = true;
    }
}

void FlightService::persist() {
    store_->saveFlights(flights_);
}
} // namespace ats

