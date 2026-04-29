#include "ats/PricingCalculator.h"
#include <algorithm>

namespace ats {

double PricingCalculator::calculate(const Flight& flight) const {
    const double cabinMultiplier = flight.cabinClass == CabinClass::Economy ? 1.0 :
        flight.cabinClass == CabinClass::Business ? 1.65 : 2.4;
    const double occupancy = flight.totalSeats > 0
        ? static_cast<double>(flight.bookedSeats) / static_cast<double>(flight.totalSeats)
        : 0.0;
    const double demandMultiplier = 1.0 + std::min(0.45, occupancy * 0.5);
    const double serviceFee = 15.0;
    const double taxRate = 0.075;
    const double subtotal = flight.baseFare * cabinMultiplier * demandMultiplier + serviceFee;
    return subtotal + subtotal * taxRate;
}

} // namespace ats

