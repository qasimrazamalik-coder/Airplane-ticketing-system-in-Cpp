#include "TestSupport.h"
#include <gtest/gtest.h>

TEST(FlightService, SearchesByRouteDateAndClass) {
    auto services = ats::test::makeServices("flight_search");
    services.flights->addFlight(ats::test::sampleFlight("F1", 20));
    auto other = ats::test::sampleFlight("F2", 20);
    other.destination = "JFK";
    other.cabinClass = ats::CabinClass::Business;
    services.flights->addFlight(other);

    const auto matches = services.flights->search("LHE", "DXB", "2026-05-01", ats::CabinClass::Economy);
    ASSERT_EQ(matches.size(), 1u);
    EXPECT_EQ(matches.front().id, "F1");
}

TEST(FlightService, ReturnsEmptyWhenNoMatches) {
    auto services = ats::test::makeServices("flight_none");
    services.flights->addFlight(ats::test::sampleFlight("F1", 20));

    EXPECT_TRUE(services.flights->search("KHI", "DXB", "2026-05-01", ats::CabinClass::Economy).empty());
}

