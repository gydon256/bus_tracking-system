// recommendation_steps.cpp
// Step definitions for features/seat_recommendation.feature

#include <cucumber-cpp/autodetect.hpp>

#include "world.h"

#include <boost/test/unit_test.hpp>

#include <string>

using cucumber::ScenarioScope;
using namespace trinity;
using namespace trinity::steps;

GIVEN("^bus \"([^\"]*)\" has a (\\d+)-row by (\\d+)-column seat layout$") {
    REGEX_PARAM(std::string, plate);
    REGEX_PARAM(int, rows);
    REGEX_PARAM(int, cols);
    ScenarioScope<World> w;
    (void)plate;
    w->standaloneBus = makeBusLayout(rows, cols, true);
}

GIVEN("^the door is at the front of the bus$") {
    ScenarioScope<World> w;
    w->standaloneBus.doorAtFront = true;
}

GIVEN("^the following customer preferences:$") {
    TABLE_PARAM(table);
    ScenarioScope<World> w;
    const auto& row = table.hashes().at(0);
    w->prefs.windowPreferred    = (row.at("windowPreferred") == "true");
    w->prefs.comfortZone        = parseComfortZone(row.at("comfortZone"));
    w->prefs.preferLowOccupancy = (row.at("preferLowOccupancy") == "true");
    w->prefs.preferQuickExit    = (row.at("preferQuickExit") == "true");
}

GIVEN("^(\\d+)% of the seats are randomly occupied$") {
    REGEX_PARAM(int, pct);
    ScenarioScope<World> w;
    randomlyOccupy(w->standaloneBus, pct / 100.0);
}

GIVEN("^all seats on bus \"([^\"]*)\" are occupied$") {
    REGEX_PARAM(std::string, plate);
    ScenarioScope<World> w;
    (void)plate;
    for (auto& s : w->standaloneBus.seats) s.isOccupied = true;
}

WHEN("^the AI recommender suggests the top (\\d+) seats?$") {
    REGEX_PARAM(int, n);
    ScenarioScope<World> w;
    w->lastRecommendations = w->system.recommender()
                                .recommend(w->standaloneBus, w->prefs, n);
    if (w->lastRecommendations.empty()) {
        w->lastResponse = "NO_SEATS_AVAILABLE";
    } else {
        w->lastResponse = "OK";
    }
}

THEN("^all recommended seats should be window seats$") {
    ScenarioScope<World> w;
    BOOST_REQUIRE(!w->lastRecommendations.empty());
    for (const auto& r : w->lastRecommendations)
        BOOST_CHECK(r.seat.isWindow);
}

THEN("^all recommended seats should be in the (FRONT|MIDDLE|BACK) zone$") {
    REGEX_PARAM(std::string, zoneStr);
    ScenarioScope<World> w;
    ComfortZone target = parseComfortZone(zoneStr);
    BOOST_REQUIRE(!w->lastRecommendations.empty());
    SeatRecommender ai;
    for (const auto& r : w->lastRecommendations) {
        // Recompute zone for the seat using the same logic as the recommender.
        const int totalRows = w->standaloneBus.rows;
        const double ratio = static_cast<double>(r.seat.row - 1) /
                             std::max(1, totalRows - 1);
        ComfortZone z =
            ratio < 1.0 / 3.0 ? ComfortZone::FRONT :
            ratio < 2.0 / 3.0 ? ComfortZone::MIDDLE : ComfortZone::BACK;
        BOOST_CHECK(z == target);
        (void)ai;
    }
}

THEN("^no recommended seat should have more than (\\d+) occupied neighbours$") {
    REGEX_PARAM(int, maxNeighbours);
    ScenarioScope<World> w;
    BOOST_REQUIRE(!w->lastRecommendations.empty());
    for (const auto& r : w->lastRecommendations) {
        int occ = 0;
        for (int dr = -1; dr <= 1; ++dr)
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int nr = r.seat.row + dr;
                int nc = r.seat.col + dc;
                if (nr < 1 || nr > w->standaloneBus.rows) continue;
                if (nc < 0 || nc >= w->standaloneBus.cols) continue;
                const Seat& n = w->standaloneBus.seats[
                    (nr - 1) * w->standaloneBus.cols + nc];
                if (n.isOccupied) ++occ;
            }
        BOOST_CHECK_LE(occ, maxNeighbours);
    }
}

THEN("^all recommended seats should be close to the door$") {
    ScenarioScope<World> w;
    BOOST_REQUIRE(!w->lastRecommendations.empty());
    const int doorRow = w->standaloneBus.doorAtFront ? 1 : w->standaloneBus.rows;
    for (const auto& r : w->lastRecommendations) {
        BOOST_CHECK_LE(std::abs(r.seat.row - doorRow), w->standaloneBus.rows / 3);
    }
}

THEN("^no recommended seat should be a window seat$") {
    ScenarioScope<World> w;
    BOOST_REQUIRE(!w->lastRecommendations.empty());
    for (const auto& r : w->lastRecommendations)
        BOOST_CHECK(!r.seat.isWindow);
}

THEN("^the recommendation list should be empty$") {
    ScenarioScope<World> w;
    BOOST_CHECK(w->lastRecommendations.empty());
}

THEN("^the recommendation should include a non-empty explanation string$") {
    ScenarioScope<World> w;
    BOOST_REQUIRE(!w->lastRecommendations.empty());
    BOOST_CHECK(!w->lastRecommendations.front().explanation.empty());
}
