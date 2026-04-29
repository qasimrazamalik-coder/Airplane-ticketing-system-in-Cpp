#include "ats/Types.h"
#include "ats/Exceptions.h"

namespace ats {

std::string toString(Role role) {
    return role == Role::Admin ? "admin" : "customer";
}

std::string toString(CabinClass cabinClass) {
    switch (cabinClass) {
    case CabinClass::Economy: return "economy";
    case CabinClass::Business: return "business";
    case CabinClass::First: return "first";
    }
    return "economy";
}

std::string toString(BookingStatus status) {
    return status == BookingStatus::Confirmed ? "confirmed" : "cancelled";
}

Role roleFromString(const std::string& value) {
    if (value == "admin") return Role::Admin;
    if (value == "customer") return Role::Customer;
    throw StorageError("Invalid role: " + value);
}

CabinClass cabinClassFromString(const std::string& value) {
    if (value == "economy") return CabinClass::Economy;
    if (value == "business") return CabinClass::Business;
    if (value == "first") return CabinClass::First;
    throw StorageError("Invalid cabin class: " + value);
}

BookingStatus bookingStatusFromString(const std::string& value) {
    if (value == "confirmed") return BookingStatus::Confirmed;
    if (value == "cancelled") return BookingStatus::Cancelled;
    throw StorageError("Invalid booking status: " + value);
}

} // namespace ats

