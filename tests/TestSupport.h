#ifndef ATS_TEST_SUPPORT_H
#define ATS_TEST_SUPPORT_H

#include "ats/BookingService.h"
#include "ats/AuthService.h"
#include <filesystem>
#include <memory>

namespace ats::test {

inline std::filesystem::path tempDir(const std::string& name) {
    auto path = std::filesystem::temp_directory_path() / ("ats_" + name);
    std::filesystem::remove_all(path);
    std::filesystem::create_directories(path);
    return path;
}

struct Services {
    std::shared_ptr<JsonStore> store;
    std::shared_ptr<Logger> logger;
    std::shared_ptr<AuthService> auth;
    std::shared_ptr<FlightService> flights;
    std::shared_ptr<BookingService> bookings;
};

inline Services makeServices(const std::string& name) {
    auto dir = tempDir(name);
    auto logger = std::make_shared<Logger>((dir / "test.log").string());
    auto store = std::make_shared<JsonStore>(dir);
    auto flights = std::make_shared<FlightService>(store, logger);
    return {
        store,
        logger,
        std::make_shared<AuthService>(store, logger),
        flights,
        std::make_shared<BookingService>(store, logger, flights)
    };
}

inline Flight sampleFlight(const std::string& id = "F1", int seats = 10) {
    Flight flight;
    flight.id = id;
    flight.origin = "LHE";
    flight.destination = "DXB";
    flight.date = "2026-05-01";
    flight.cabinClass = CabinClass::Economy;
    flight.totalSeats = seats;
    flight.baseFare = 200.0;
    return flight;
}

} // namespace ats::test

#endif

