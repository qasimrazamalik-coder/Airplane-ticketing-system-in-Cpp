#include "TestSupport.h"
#include "ats/PricingCalculator.h"
#include <gtest/gtest.h>

TEST(PricingCalculator, AppliesCabinAndDemandMultipliers) {
    ats::PricingCalculator pricing;
    auto economy = ats::test::sampleFlight("E", 100);
    auto business = economy;
    business.cabinClass = ats::CabinClass::Business;
    business.bookedSeats = 80;

    EXPECT_GT(pricing.calculate(economy), economy.baseFare);
    EXPECT_GT(pricing.calculate(business), pricing.calculate(economy));
}

