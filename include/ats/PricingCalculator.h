#ifndef ATS_PRICING_CALCULATOR_H
#define ATS_PRICING_CALCULATOR_H

#include "ats/Flight.h"

namespace ats {

/** Calculates final fare using demand, cabin multiplier, fees, and taxes. */
class PricingCalculator {
public:
    double calculate(const Flight& flight) const;
};

} // namespace ats

#endif
