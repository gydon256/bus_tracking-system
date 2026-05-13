// main.cpp
// Console demo for the Trinity Travels AI seat-recommendation algorithm.
// Build with the provided CMakeLists.txt and run ./trinity_demo.

#include "booking_system.h"
#include "seat_recommender.h"

#include <iomanip>
#include <iostream>
#include <string>

using namespace trinity;

static void printRecommendations(const std::vector<Recommendation>& recs) {
    if (recs.empty()) {
        std::cout << "  (no seats available)\n";
        return;
    }
    int rank = 1;
    for (const auto& r : recs) {
        std::cout << "  #" << rank++ << "  seat=" << std::setw(4) << std::left << r.seat.label
                  << "  score=" << std::fixed << std::setprecision(2) << r.score
                  << "  -> " << r.explanation << "\n";
    }
}

int main() {
    std::cout << "Trinity Travels - AI Seat Recommendation demo\n";
    std::cout << "=============================================\n\n";

    // Build a 10x4 bus and randomly fill 30% of seats.
    BusLayout bus = makeBusLayout(/*rows=*/10, /*cols=*/4, /*doorAtFront=*/true);
    randomlyOccupy(bus, 0.30, /*seed=*/2026);

    SeatRecommender ai;

    auto demo = [&](const std::string& title, Preferences p) {
        std::cout << title << "\n";
        printRecommendations(ai.recommend(bus, p, 5));
        std::cout << "\n";
    };

    {
        Preferences p;
        p.windowPreferred = true;
        p.comfortZone     = ComfortZone::FRONT;
        p.preferLowOccupancy = true;
        p.preferQuickExit = false;
        demo("Profile A: window seat, front, quiet ride", p);
    }
    {
        Preferences p;
        p.windowPreferred = false;
        p.comfortZone     = ComfortZone::ANY;
        p.preferLowOccupancy = false;
        p.preferQuickExit = true;
        demo("Profile B: aisle seat, near the door for quick exit", p);
    }
    {
        Preferences p;
        p.windowPreferred = true;
        p.comfortZone     = ComfortZone::MIDDLE;
        p.preferLowOccupancy = true;
        p.preferQuickExit = false;
        demo("Profile C: middle of the bus, smooth ride", p);
    }

    // Tiny end-to-end booking flow for a sanity check.
    BookingSystem sys;
    Trip t;
    t.id = "T101";
    t.origin = "Kampala";
    t.destination = "Mbarara";
    t.type = TripType::EXPRESS;
    t.date = "2026-05-20";
    t.departure = "08:00";
    t.busPlate = "UAA123X";
    t.fareUgx = 35000;
    t.layout = makeBusLayout(10, 4);
    sys.addTrip(t);

    std::cout << "Register: " << sys.registerUser("alice@example.com",
                                                  "Alice Nakato",
                                                  "+256770111222",
                                                  "Str0ng#Pass") << "\n";
    std::cout << "Login:    " << sys.login("alice@example.com", "Str0ng#Pass") << "\n";
    auto bookId = sys.bookSeat("alice@example.com", "T101", "3A");
    std::cout << "Booking:  " << bookId << "\n";
    std::cout << "Pay VISA: " << sys.pay(bookId, 35000, PaymentMethod::VISA, true) << "\n";
    return 0;
}
