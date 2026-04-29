#include "ats/AuthService.h"
#include "ats/BookingService.h"
#include "ats/ConsoleUI.h"
#include "ats/Exceptions.h"
#include "ats/FlightService.h"
#include "ats/JsonStore.h"
#include "ats/Logger.h"
#include <filesystem>
#include <iostream>
#include <memory>

int main() {
    try {
        const std::filesystem::path dataPath = "data";
        auto logger = std::make_shared<ats::Logger>("airplane-ticketing.log");
        auto store = std::make_shared<ats::JsonStore>(dataPath);
        auto auth = std::make_shared<ats::AuthService>(store, logger);
        auto flights = std::make_shared<ats::FlightService>(store, logger);
        auto bookings = std::make_shared<ats::BookingService>(store, logger, flights);

        try {
            auth->registerUser("admin", "admin123", ats::Role::Admin);
            logger->info("Seeded default admin");
        } catch (const ats::AuthError&) {
        }

        ats::ConsoleUI ui(auth, flights, bookings);
        ui.run();
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
