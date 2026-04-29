#include "ats/JsonStore.h"
#include "ats/Exceptions.h"
#include <fstream>
#include <sstream>

namespace ats {
namespace {
std::string escape(const std::string& value) {
    std::string out;
    for (char c : value) {
        if (c == '"' || c == '\\') out.push_back('\\');
        out.push_back(c);
    }
    return out;
}

std::string getString(const std::string& json, const std::string& key) {
    const std::string pattern = "\"" + key + "\":\"";
    const auto start = json.find(pattern);
    if (start == std::string::npos) throw StorageError("Missing key: " + key);
    std::string out;
    bool escaped = false;
    for (std::size_t i = start + pattern.size(); i < json.size(); ++i) {
        const char c = json[i];
        if (escaped) {
            out.push_back(c);
            escaped = false;
        } else if (c == '\\') {
            escaped = true;
        } else if (c == '"') {
            return out;
        } else {
            out.push_back(c);
        }
    }
    throw StorageError("Unterminated string for key: " + key);
}

double getNumber(const std::string& json, const std::string& key) {
    const std::string pattern = "\"" + key + "\":";
    const auto start = json.find(pattern);
    if (start == std::string::npos) throw StorageError("Missing key: " + key);
    const auto valueStart = start + pattern.size();
    const auto valueEnd = json.find_first_of(",}", valueStart);
    if (valueEnd == std::string::npos) throw StorageError("Malformed number for key: " + key);
    return std::stod(json.substr(valueStart, valueEnd - valueStart));
}

template <typename Parser>
auto loadJsonLines(const std::filesystem::path& path, Parser parser) {
    using Result = decltype(parser(std::declval<std::string>()));
    std::vector<Result> values;
    if (!std::filesystem::exists(path)) return values;
    std::ifstream file(path);
    if (!file) throw StorageError("Cannot open file: " + path.string());
    std::string line;
    int lineNo = 0;
    while (std::getline(file, line)) {
        ++lineNo;
        if (line.empty()) continue;
        try {
            values.push_back(parser(line));
        } catch (const std::exception& ex) {
            throw StorageError(path.string() + ":" + std::to_string(lineNo) + " " + ex.what());
        }
    }
    return values;
}

template <typename Writer>
void writeJsonLines(const std::filesystem::path& path, Writer writer) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream file(path, std::ios::trunc);
    if (!file) throw StorageError("Cannot write file: " + path.string());
    writer(file);
}
} // namespace

JsonStore::JsonStore(std::filesystem::path dataDirectory) : dataDirectory_(std::move(dataDirectory)) {}

std::vector<User> JsonStore::loadUsers() const {
    return loadJsonLines(usersPath(), [](const std::string& line) {
        return User{
            getString(line, "id"),
            getString(line, "username"),
            getString(line, "passwordSalt"),
            getString(line, "passwordHash"),
            roleFromString(getString(line, "role"))
        };
    });
}

std::vector<Flight> JsonStore::loadFlights() const {
    return loadJsonLines(flightsPath(), [](const std::string& line) {
        Flight flight;
        flight.id = getString(line, "id");
        flight.origin = getString(line, "origin");
        flight.destination = getString(line, "destination");
        flight.date = getString(line, "date");
        flight.cabinClass = cabinClassFromString(getString(line, "cabinClass"));
        flight.totalSeats = static_cast<int>(getNumber(line, "totalSeats"));
        flight.bookedSeats = static_cast<int>(getNumber(line, "bookedSeats"));
        flight.baseFare = getNumber(line, "baseFare");
        return flight;
    });
}

std::vector<Booking> JsonStore::loadBookings() const {
    return loadJsonLines(bookingsPath(), [](const std::string& line) {
        Booking booking;
        booking.id = getString(line, "id");
        booking.userId = getString(line, "userId");
        booking.flightId = getString(line, "flightId");
        booking.seatNumber = getString(line, "seatNumber");
        booking.amountPaid = getNumber(line, "amountPaid");
        booking.status = bookingStatusFromString(getString(line, "status"));
        booking.receiptId = getString(line, "receiptId");
        return booking;
    });
}

void JsonStore::saveUsers(const std::vector<User>& users) const {
    writeJsonLines(usersPath(), [&](std::ofstream& file) {
        for (const auto& user : users) {
            file << "{\"id\":\"" << escape(user.id)
                 << "\",\"username\":\"" << escape(user.username)
                 << "\",\"passwordSalt\":\"" << escape(user.passwordSalt)
                 << "\",\"passwordHash\":\"" << escape(user.passwordHash)
                 << "\",\"role\":\"" << toString(user.role) << "\"}\n";
        }
    });
}

void JsonStore::saveFlights(const std::vector<Flight>& flights) const {
    writeJsonLines(flightsPath(), [&](std::ofstream& file) {
        for (const auto& flight : flights) {
            file << "{\"id\":\"" << escape(flight.id)
                 << "\",\"origin\":\"" << escape(flight.origin)
                 << "\",\"destination\":\"" << escape(flight.destination)
                 << "\",\"date\":\"" << escape(flight.date)
                 << "\",\"cabinClass\":\"" << toString(flight.cabinClass)
                 << "\",\"totalSeats\":" << flight.totalSeats
                 << ",\"bookedSeats\":" << flight.bookedSeats
                 << ",\"baseFare\":" << flight.baseFare << "}\n";
        }
    });
}

void JsonStore::saveBookings(const std::vector<Booking>& bookings) const {
    writeJsonLines(bookingsPath(), [&](std::ofstream& file) {
        for (const auto& booking : bookings) {
            file << "{\"id\":\"" << escape(booking.id)
                 << "\",\"userId\":\"" << escape(booking.userId)
                 << "\",\"flightId\":\"" << escape(booking.flightId)
                 << "\",\"seatNumber\":\"" << escape(booking.seatNumber)
                 << "\",\"amountPaid\":" << booking.amountPaid
                 << ",\"status\":\"" << toString(booking.status)
                 << "\",\"receiptId\":\"" << escape(booking.receiptId) << "\"}\n";
        }
    });
}

std::filesystem::path JsonStore::usersPath() const { return dataDirectory_ / "users.jsonl"; }
std::filesystem::path JsonStore::flightsPath() const { return dataDirectory_ / "flights.jsonl"; }
std::filesystem::path JsonStore::bookingsPath() const { return dataDirectory_ / "bookings.jsonl"; }

} // namespace ats

