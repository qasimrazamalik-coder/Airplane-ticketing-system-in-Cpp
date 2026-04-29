#ifndef ATS_FLIGHT_SERVICE_H
#define ATS_FLIGHT_SERVICE_H

#include "ats/Flight.h"
#include "ats/JsonStore.h"
#include "ats/Logger.h"
#include <memory>
#include <optional>
#include <vector>

namespace ats {

/** Owns flight inventory, search, and seat availability controls. */
class FlightService {
public:
    FlightService(std::shared_ptr<JsonStore> store, std::shared_ptr<Logger> logger);
    Flight addFlight(Flight flight);
    void removeFlight(const std::string& flightId);
    void updateFlight(const Flight& flight);
    std::optional<Flight> findById(const std::string& flightId);
    std::vector<Flight> search(const std::string& origin, const std::string& destination,
                               const std::string& date, std::optional<CabinClass> cabinClass);
    std::vector<Flight> all();
    void reserveSeat(const std::string& flightId);
    void releaseSeat(const std::string& flightId);

private:
    void ensureLoaded();
    void persist();
    std::shared_ptr<JsonStore> store_;
    std::shared_ptr<Logger> logger_;
    bool loaded_{false};
    std::vector<Flight> flights_;
};

} // namespace ats

#endif
