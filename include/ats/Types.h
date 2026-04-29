#ifndef ATS_TYPES_H
#define ATS_TYPES_H

#include <string>

namespace ats {

/** User role used for menu authorization. */
enum class Role { Admin, Customer };

/** Travel class used by flights, search, and pricing. */
enum class CabinClass { Economy, Business, First };

/** Booking lifecycle state. */
enum class BookingStatus { Confirmed, Cancelled };

std::string toString(Role role);
std::string toString(CabinClass cabinClass);
std::string toString(BookingStatus status);
Role roleFromString(const std::string& value);
CabinClass cabinClassFromString(const std::string& value);
BookingStatus bookingStatusFromString(const std::string& value);

} // namespace ats

#endif

