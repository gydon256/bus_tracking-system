// booking_system.h
// Minimal in-memory booking system for Trinity Travels.
// Implements just enough behaviour for the Gherkin scenarios to be executable.

#ifndef TRINITY_BOOKING_SYSTEM_H
#define TRINITY_BOOKING_SYSTEM_H

#include "seat_recommender.h"

#include <chrono>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace trinity {

enum class TripType { NORMAL, EXPRESS };

enum class PaymentMethod { VISA, MOBILE_MONEY, CASH_ON_BOARDING };

enum class BookingStatus {
    RESERVED,
    RESERVED_UNPAID,
    CONFIRMED,
    CANCELLED
};

struct User {
    std::string email;
    std::string fullName;
    std::string phone;
    std::string passwordHash; // toy hash: plain text for the demo
    int failedAttempts = 0;
    bool locked = false;
    std::chrono::system_clock::time_point lockedUntil{};
};

struct Trip {
    std::string id;
    std::string origin;
    std::string destination;
    TripType type;
    std::string date;       // ISO yyyy-mm-dd
    std::string departure;  // HH:MM
    std::string busPlate;
    int fareUgx = 0;
    std::vector<std::string> intermediateStations;
    BusLayout layout;
};

struct Booking {
    std::string id;
    std::string userEmail;
    std::string tripId;
    std::string seatLabel;
    BookingStatus status;
    std::optional<PaymentMethod> method;
};

class BookingSystem {
public:
    // ---- Authentication --------------------------------------------------
    std::string registerUser(const std::string& email,
                             const std::string& fullName,
                             const std::string& phone,
                             const std::string& password);

    std::string login(const std::string& email, const std::string& password);

    bool isLoggedIn(const std::string& email) const;

    // ---- Trip management -------------------------------------------------
    void addTrip(const Trip& trip);
    std::vector<Trip> searchTrips(const std::string& origin,
                                  const std::string& destination,
                                  const std::string& date) const;
    const Trip* findTrip(const std::string& tripId) const;
    Trip* findTripMutable(const std::string& tripId);

    // ---- Booking ---------------------------------------------------------
    std::string bookSeat(const std::string& email,
                         const std::string& tripId,
                         const std::string& seatLabel);

    std::string pay(const std::string& bookingId,
                    int amountUgx,
                    PaymentMethod method,
                    bool gatewayApproves = true);

    std::string selectCashOnBoarding(const std::string& bookingId);

    std::string cancelBooking(const std::string& bookingId,
                              bool initiatedBySystem = false);

    // Runs the auto-cancellation policy: unpaid bookings on trips departing
    // within the next hour from `now` (and where the customer has not checked
    // in) are cancelled by the system.
    int runAutoCancellation(const std::string& nowIso);

    Booking* findBooking(const std::string& bookingId);
    const Booking* findBooking(const std::string& bookingId) const;

    // ---- Utility for tests ----------------------------------------------
    void setCheckedIn(const std::string& bookingId, bool checkedIn);

    SeatRecommender& recommender() { return recommender_; }

    static const char* toString(BookingStatus s);
    static const char* toString(PaymentMethod m);
    static const char* toString(TripType t);
    static PaymentMethod parsePaymentMethod(const std::string& s);
    static TripType parseTripType(const std::string& s);

private:
    std::unordered_map<std::string, User> users_;
    std::unordered_map<std::string, bool> sessions_; // email -> logged in
    std::map<std::string, Trip> trips_;
    std::map<std::string, Booking> bookings_;
    std::unordered_map<std::string, bool> checkedIn_;
    SeatRecommender recommender_{};
    int nextBookingSeq_ = 1;

    Seat* findSeat(Trip& trip, const std::string& label);
    const Seat* findSeat(const Trip& trip, const std::string& label) const;
};

} // namespace trinity

#endif // TRINITY_BOOKING_SYSTEM_H
