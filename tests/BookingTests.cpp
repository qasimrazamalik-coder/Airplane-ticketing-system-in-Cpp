#include "TestSupport.h"
#include "ats/Exceptions.h"
#include <gtest/gtest.h>

TEST(BookingService, BooksAndCancelsSeat) {
    auto services = ats::test::makeServices("booking_cancel");
    auto user = services.auth->registerUser("alice", "secret1", ats::Role::Customer);
    services.flights->addFlight(ats::test::sampleFlight("F1", 2));

    auto booking = services.bookings->book(user.id, "F1");
    EXPECT_EQ(booking.seatNumber, "1A");
    EXPECT_EQ(services.flights->findById("F1")->availableSeats(), 1);

    services.bookings->cancel(booking.id, user.id);
    EXPECT_EQ(services.flights->findById("F1")->availableSeats(), 2);
}

TEST(BookingService, RejectsSoldOutFlight) {
    auto services = ats::test::makeServices("booking_soldout");
    auto user = services.auth->registerUser("alice", "secret1", ats::Role::Customer);
    services.flights->addFlight(ats::test::sampleFlight("F1", 1));

    services.bookings->book(user.id, "F1");
    EXPECT_THROW(services.bookings->book(user.id, "F1"), ats::BookingError);
}

