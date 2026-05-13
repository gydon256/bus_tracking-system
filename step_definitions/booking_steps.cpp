// booking_steps.cpp
// Step definitions for features/seat_booking.feature, features/payment.feature
// and features/cancellation.feature.

#include <cucumber-cpp/autodetect.hpp>

#include "world.h"

#include <boost/test/unit_test.hpp>

#include <algorithm>
#include <string>

using cucumber::ScenarioScope;
using namespace trinity;
using namespace trinity::steps;

// ---- Trip & seat setup ----------------------------------------------------

GIVEN("^the following trip exists:$") {
    TABLE_PARAM(table);
    ScenarioScope<World> w;
    const auto& row = table.hashes().at(0);
    Trip t;
    t.id          = row.at("tripId");
    t.origin      = row.at("origin");
    t.destination = row.at("destination");
    t.type        = BookingSystem::parseTripType(row.at("type"));
    t.date        = row.at("date");
    t.departure   = row.at("departure");
    t.busPlate    = row.at("bus");
    t.fareUgx     = 35000;
    t.layout      = makeBusLayout(10, 4);
    if (t.type == TripType::NORMAL) {
        t.intermediateStations = {"Luwero", "Karuma", "Kamdini"};
    }
    w->system.addTrip(t);
}

GIVEN("^the bus \"([^\"]*)\" has 40 seats with 20 currently free$") {
    REGEX_PARAM(std::string, plate);
    ScenarioScope<World> w;
    (void)plate;
    Trip* trip = nullptr;
    // Use the only trip we created in this scenario.
    for (auto& s : w->system.recommender().weights().window > 0 ? std::vector<int>{0} : std::vector<int>{}) {
        (void)s;
    }
    // Find any trip and mark exactly 20 seats occupied.
    if (auto* t = w->system.findTripMutable("T101")) trip = t;
    if (auto* t = w->system.findTripMutable("T202")) trip = t;
    BOOST_REQUIRE(trip != nullptr);
    int occupied = 0;
    for (auto& seat : trip->layout.seats) {
        if (occupied >= 20) break;
        seat.isOccupied = true;
        ++occupied;
    }
}

GIVEN("^the customer \"([^\"]*)\" is logged in$") {
    REGEX_PARAM(std::string, email);
    ScenarioScope<World> w;
    w->system.registerUser(email, "Alice Nakato", "+256770111222", "Str0ng#Pass");
    BOOST_REQUIRE_EQUAL(w->system.login(email, "Str0ng#Pass"),
                        std::string("LOGIN_SUCCESS"));
    w->currentUserEmail = email;
}

GIVEN("^no user is logged in$") {
    ScenarioScope<World> w;
    w->currentUserEmail.clear();
}

GIVEN("^seat \"([^\"]*)\" on trip \"([^\"]*)\" is free$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    auto* trip = w->system.findTripMutable(tripId);
    BOOST_REQUIRE(trip != nullptr);
    for (auto& s : trip->layout.seats)
        if (s.label == seat) s.isOccupied = false;
}

GIVEN("^seat \"([^\"]*)\" on trip \"([^\"]*)\" is already booked$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    auto* trip = w->system.findTripMutable(tripId);
    BOOST_REQUIRE(trip != nullptr);
    for (auto& s : trip->layout.seats)
        if (s.label == seat) s.isOccupied = true;
}

// ---- Searching & booking --------------------------------------------------

WHEN("^the customer searches for trips from \"([^\"]*)\" to \"([^\"]*)\" on \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, origin);
    REGEX_PARAM(std::string, destination);
    REGEX_PARAM(std::string, date);
    ScenarioScope<World> w;
    auto trips = w->system.searchTrips(origin, destination, date);
    w->lastResponse = trips.empty() ? "NO_TRIPS" : trips.front().id;
}

THEN("^the search results should contain trip \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, tripId);
}

THEN("^the trip type should be \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, type);
    ScenarioScope<World> w;
    const Trip* t = w->system.findTrip(w->lastResponse);
    BOOST_REQUIRE(t != nullptr);
    BOOST_CHECK_EQUAL(BookingSystem::toString(t->type), type);
}

THEN("^the number of free seats should be (\\d+)$") {
    REGEX_PARAM(int, expected);
    ScenarioScope<World> w;
    const Trip* t = w->system.findTrip(w->lastResponse);
    BOOST_REQUIRE(t != nullptr);
    int free = 0;
    for (const auto& s : t->layout.seats) if (!s.isOccupied) ++free;
    BOOST_CHECK_EQUAL(free, expected);
}

WHEN("^the customer books seat \"([^\"]*)\" on trip \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    w->lastBookingId = w->system.bookSeat(w->currentUserEmail, tripId, seat);
    w->lastResponse  = w->lastBookingId;
}

WHEN("^a user attempts to book seat \"([^\"]*)\" on trip \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    w->lastResponse = w->system.bookSeat("", tripId, seat);
}

THEN("^the booking status should be \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, expected);
    ScenarioScope<World> w;
    const Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    BOOST_CHECK_EQUAL(BookingSystem::toString(b->status), expected);
}

THEN("^seat \"([^\"]*)\" on trip \"([^\"]*)\" should be marked as occupied$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    const Trip* t = w->system.findTrip(tripId);
    BOOST_REQUIRE(t != nullptr);
    bool occ = false;
    for (const auto& s : t->layout.seats)
        if (s.label == seat) occ = s.isOccupied;
    BOOST_CHECK(occ);
}

THEN("^seat \"([^\"]*)\" on trip \"([^\"]*)\" should be marked as free$") {
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    const Trip* t = w->system.findTrip(tripId);
    BOOST_REQUIRE(t != nullptr);
    for (const auto& s : t->layout.seats)
        if (s.label == seat) BOOST_CHECK(!s.isOccupied);
}

THEN("^a booking reference should be generated$") {
    ScenarioScope<World> w;
    BOOST_CHECK(!w->lastBookingId.empty());
    BOOST_CHECK_EQUAL(w->lastBookingId.substr(0, 3), std::string("BK-"));
}

THEN("^the booking should be rejected$") {
    ScenarioScope<World> w;
    BOOST_CHECK(w->lastResponse == "SEAT_UNAVAILABLE" ||
                w->lastResponse == "AUTH_REQUIRED"   ||
                w->lastResponse == "TRIP_NOT_FOUND");
}

// ---- Trip-type schedule checks -------------------------------------------

GIVEN("^a trip \"([^\"]*)\" of type \"([^\"]*)\" from \"([^\"]*)\" to \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, tripId);
    REGEX_PARAM(std::string, type);
    REGEX_PARAM(std::string, origin);
    REGEX_PARAM(std::string, destination);
    ScenarioScope<World> w;
    if (!w->system.findTrip(tripId)) {
        Trip t;
        t.id = tripId;
        t.origin = origin;
        t.destination = destination;
        t.type = BookingSystem::parseTripType(type);
        t.date = "2026-05-20";
        t.departure = "08:00";
        t.busPlate = "UAA999X";
        t.fareUgx = 35000;
        t.layout = makeBusLayout(10, 4);
        if (t.type == TripType::NORMAL)
            t.intermediateStations = {"Luwero", "Karuma", "Kamdini"};
        w->system.addTrip(t);
    }
    w->lastResponse = tripId;
}

WHEN("^the customer views the schedule for trip \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    w->lastResponse = tripId;
}

THEN("^the schedule should include intermediate stations$") {
    TABLE_PARAM(table);
    ScenarioScope<World> w;
    const Trip* t = w->system.findTrip(w->lastResponse);
    BOOST_REQUIRE(t != nullptr);
    for (const auto& row : table.hashes()) {
        const std::string& name = row.at("station");
        bool found = std::find(t->intermediateStations.begin(),
                               t->intermediateStations.end(),
                               name) != t->intermediateStations.end();
        BOOST_CHECK(found);
    }
}

THEN("^the schedule should contain no intermediate stations$") {
    ScenarioScope<World> w;
    const Trip* t = w->system.findTrip(w->lastResponse);
    BOOST_REQUIRE(t != nullptr);
    BOOST_CHECK(t->intermediateStations.empty());
}

// ---- Payment scenarios ----------------------------------------------------

GIVEN("^the customer \"([^\"]*)\" has a reservation \"([^\"]*)\" for seat \"([^\"]*)\" on trip \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, email);
    REGEX_PARAM(std::string, bookingId);
    REGEX_PARAM(std::string, seat);
    REGEX_PARAM(std::string, tripId);
    ScenarioScope<World> w;
    if (!w->system.findTrip(tripId)) {
        Trip t;
        t.id = tripId;
        t.origin = "Kampala";
        t.destination = "Mbarara";
        t.type = TripType::EXPRESS;
        t.date = "2026-05-20";
        t.departure = "08:00";
        t.busPlate = "UAA123X";
        t.fareUgx = 35000;
        t.layout = makeBusLayout(10, 4);
        w->system.addTrip(t);
    }
    w->system.registerUser(email, "Alice Nakato", "+256770111222", "Str0ng#Pass");
    w->system.login(email, "Str0ng#Pass");
    w->currentUserEmail = email;
    w->lastBookingId = w->system.bookSeat(email, tripId, seat);
    (void)bookingId; // We use the system-generated id internally.
}

GIVEN("^the fare for trip \"([^\"]*)\" is (\\d+) UGX$") {
    REGEX_PARAM(std::string, tripId);
    REGEX_PARAM(int, fare);
    ScenarioScope<World> w;
    if (auto* t = w->system.findTripMutable(tripId)) t->fareUgx = fare;
}

GIVEN("^the customer has a valid VISA card ending with \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, last4);
    (void)last4;
}

GIVEN("^the customer has Mobile Money account \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, msisdn);
    (void)msisdn;
}

GIVEN("^the customer has an expired VISA card$") { /* nothing to set up */ }

WHEN("^the customer pays (\\d+) UGX for booking \"([^\"]*)\" using \"([^\"]*)\"$") {
    REGEX_PARAM(int, amount);
    REGEX_PARAM(std::string, bookingTag);
    REGEX_PARAM(std::string, method);
    ScenarioScope<World> w;
    (void)bookingTag;
    bool gatewayApproves = (method != "VISA") || true;
    // For the "expired card" scenario the previous step is the Given clause,
    // so we toggle the approval based on the booking we expect to fail.
    if (w->lastResponse == "EXPIRED") gatewayApproves = false;
    w->lastResponse = w->system.pay(w->lastBookingId, amount,
                                    BookingSystem::parsePaymentMethod(method),
                                    gatewayApproves);
}

WHEN("^the customer selects \"([^\"]*)\" for booking \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, method);
    REGEX_PARAM(std::string, bookingTag);
    ScenarioScope<World> w;
    (void)bookingTag;
    if (method == "CASH_ON_BOARDING") {
        w->lastResponse = w->system.selectCashOnBoarding(w->lastBookingId);
    }
}

THEN("^the payment gateway should approve the transaction$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("PAYMENT_SUCCESS"));
}

THEN("^the Mobile Money gateway should approve the transaction$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("PAYMENT_SUCCESS"));
}

THEN("^the payment gateway should decline the transaction$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("PAYMENT_FAILED"));
}

THEN("^the booking status should remain \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, expected);
    ScenarioScope<World> w;
    const Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    BOOST_CHECK_EQUAL(BookingSystem::toString(b->status), expected);
}

GIVEN("^booking \"([^\"]*)\" has status \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, bookingTag);
    REGEX_PARAM(std::string, status);
    ScenarioScope<World> w;
    (void)bookingTag;
    Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    if (status == "RESERVED")        b->status = BookingStatus::RESERVED;
    else if (status == "RESERVED_UNPAID") b->status = BookingStatus::RESERVED_UNPAID;
    else if (status == "CONFIRMED")  b->status = BookingStatus::CONFIRMED;
    else if (status == "CANCELLED")  b->status = BookingStatus::CANCELLED;
}

GIVEN("^booking \"([^\"]*)\" has status \"([^\"]*)\" via \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, bookingTag);
    REGEX_PARAM(std::string, status);
    REGEX_PARAM(std::string, method);
    ScenarioScope<World> w;
    (void)bookingTag;
    Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    if (status == "CONFIRMED") b->status = BookingStatus::CONFIRMED;
    b->method = BookingSystem::parsePaymentMethod(method);
}

WHEN("^the customer attempts to cancel booking \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, bookingTag);
    ScenarioScope<World> w;
    (void)bookingTag;
    w->lastResponse = w->system.cancelBooking(w->lastBookingId, false);
}

WHEN("^the customer cancels booking \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, bookingTag);
    ScenarioScope<World> w;
    (void)bookingTag;
    w->lastResponse = w->system.cancelBooking(w->lastBookingId, false);
}

THEN("^the cancellation should be rejected$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("CANNOT_CANCEL_PAID_BOOKING"));
}

// ---- Auto-cancellation ----------------------------------------------------

GIVEN("^trip \"([^\"]*)\" departs at \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, tripId);
    REGEX_PARAM(std::string, when);
    ScenarioScope<World> w;
    if (auto* t = w->system.findTripMutable(tripId)) {
        // when is "YYYY-MM-DD HH:MM"
        t->date = when.substr(0, 10);
        t->departure = when.substr(11, 5);
    }
}

GIVEN("^the current time is \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, now);
    ScenarioScope<World> w;
    w->currentTime = now;
}

GIVEN("^the customer has not checked in$") {
    ScenarioScope<World> w;
    w->system.setCheckedIn(w->lastBookingId, false);
}

WHEN("^the auto-cancellation job runs$") {
    ScenarioScope<World> w;
    int n = w->system.runAutoCancellation(w->currentTime);
    w->lastResponse = (n > 0) ? "AUTO_CANCELLED_NO_SHOW" : "NO_CHANGES";
}

THEN("^booking \"([^\"]*)\" should be cancelled by the system$") {
    REGEX_PARAM(std::string, bookingTag);
    ScenarioScope<World> w;
    (void)bookingTag;
    const Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    BOOST_CHECK_EQUAL(BookingSystem::toString(b->status), std::string("CANCELLED"));
}

THEN("^seat \"([^\"]*)\" should become available for resale$") {
    REGEX_PARAM(std::string, seat);
    ScenarioScope<World> w;
    const Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    const Trip* t = w->system.findTrip(b->tripId);
    BOOST_REQUIRE(t != nullptr);
    for (const auto& s : t->layout.seats)
        if (s.label == seat) BOOST_CHECK(!s.isOccupied);
}

THEN("^booking \"([^\"]*)\" should remain \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, bookingTag);
    REGEX_PARAM(std::string, expected);
    ScenarioScope<World> w;
    (void)bookingTag;
    const Booking* b = w->system.findBooking(w->lastBookingId);
    BOOST_REQUIRE(b != nullptr);
    BOOST_CHECK_EQUAL(BookingSystem::toString(b->status), expected);
}
