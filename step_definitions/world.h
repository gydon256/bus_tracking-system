// world.h
// Shared "World" object for cucumber-cpp step definitions.
// Stores the BookingSystem, the most-recent response code, and any
// scenario-scoped state (last booking id, last recommendation list, etc.).

#ifndef TRINITY_STEPS_WORLD_H
#define TRINITY_STEPS_WORLD_H

#include "booking_system.h"
#include "seat_recommender.h"

#include <string>
#include <vector>

namespace trinity { namespace steps {

struct World {
    BookingSystem system;
    BusLayout    standaloneBus;        // for AI-only scenarios
    Preferences  prefs;
    std::vector<Recommendation> lastRecommendations;
    std::string  lastResponse;
    std::string  lastBookingId;
    std::string  currentUserEmail;
    std::string  currentTime;          // ISO-style timestamp set by tests
};

}} // namespace trinity::steps

#endif // TRINITY_STEPS_WORLD_H
