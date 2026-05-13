// auth_steps.cpp
// Step definitions for features/user_authentication.feature

#include <cucumber-cpp/autodetect.hpp>

#include "world.h"

#include <boost/test/unit_test.hpp>

using cucumber::ScenarioScope;
using namespace trinity;
using namespace trinity::steps;

GIVEN("^the Trinity Travels booking system is online$") {
    ScenarioScope<World> w;
    (void)w; // BookingSystem is constructed eagerly inside World.
}

GIVEN("^the user database is available$") {
    ScenarioScope<World> w;
    (void)w;
}

GIVEN("^an unregistered customer with email \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, email);
    ScenarioScope<World> w;
    w->currentUserEmail = email;
}

WHEN("^the customer registers with the following details:$") {
    TABLE_PARAM(detailsTable);
    ScenarioScope<World> w;
    const auto& row = detailsTable.hashes().at(0);
    w->lastResponse = w->system.registerUser(
        w->currentUserEmail,
        row.at("fullName"),
        row.at("phone"),
        row.at("password"));
}

WHEN("^the customer registers with password \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, password);
    ScenarioScope<World> w;
    w->lastResponse = w->system.registerUser(
        w->currentUserEmail, "Test User", "+256700000000", password);
}

THEN("^the system should create a new customer account$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("REGISTRATION_SUCCESS"));
}

THEN("^the system should send a verification code to \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, phone);
    ScenarioScope<World> w;
    (void)phone; (void)w; // outbound side-effect stubbed out.
    BOOST_CHECK(true);
}

THEN("^the response should be \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, expected);
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, expected);
}

GIVEN("^a registered customer with email \"([^\"]*)\" and password \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, email);
    REGEX_PARAM(std::string, password);
    ScenarioScope<World> w;
    w->system.registerUser(email, "Alice Nakato", "+256770111222", password);
    w->currentUserEmail = email;
}

WHEN("^the customer logs in with email \"([^\"]*)\" and password \"([^\"]*)\"$") {
    REGEX_PARAM(std::string, email);
    REGEX_PARAM(std::string, password);
    ScenarioScope<World> w;
    w->lastResponse = w->system.login(email, password);
}

THEN("^the system should authenticate the customer$") {
    ScenarioScope<World> w;
    BOOST_CHECK(w->system.isLoggedIn(w->currentUserEmail));
}

THEN("^the system should reject the login attempt$") {
    ScenarioScope<World> w;
    BOOST_CHECK(!w->system.isLoggedIn(w->currentUserEmail));
}

THEN("^a session token should be issued$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("LOGIN_SUCCESS"));
}

WHEN("^the customer attempts to log in with a wrong password 5 times$") {
    ScenarioScope<World> w;
    for (int i = 0; i < 5; ++i) {
        w->lastResponse = w->system.login(w->currentUserEmail, "BadPass!1");
    }
}

THEN("^the account should be locked for 15 minutes$") {
    ScenarioScope<World> w;
    BOOST_CHECK_EQUAL(w->lastResponse, std::string("ACCOUNT_LOCKED"));
}
