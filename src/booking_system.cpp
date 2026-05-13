// booking_system.cpp
// In-memory implementation of the Trinity Travels booking domain.

#include "booking_system.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <regex>
#include <sstream>
#include <stdexcept>

namespace trinity {

const char* BookingSystem::toString(BookingStatus s) {
    switch (s) {
        case BookingStatus::RESERVED:        return "RESERVED";
        case BookingStatus::RESERVED_UNPAID: return "RESERVED_UNPAID";
        case BookingStatus::CONFIRMED:       return "CONFIRMED";
        case BookingStatus::CANCELLED:       return "CANCELLED";
    }
    return "UNKNOWN";
}

const char* BookingSystem::toString(PaymentMethod m) {
    switch (m) {
        case PaymentMethod::VISA:              return "VISA";
        case PaymentMethod::MOBILE_MONEY:      return "MOBILE_MONEY";
        case PaymentMethod::CASH_ON_BOARDING:  return "CASH_ON_BOARDING";
    }
    return "UNKNOWN";
}

const char* BookingSystem::toString(TripType t) {
    return t == TripType::EXPRESS ? "EXPRESS" : "NORMAL";
}

PaymentMethod BookingSystem::parsePaymentMethod(const std::string& s) {
    if (s == "VISA")              return PaymentMethod::VISA;
    if (s == "MOBILE_MONEY")      return PaymentMethod::MOBILE_MONEY;
    if (s == "CASH_ON_BOARDING")  return PaymentMethod::CASH_ON_BOARDING;
    throw std::invalid_argument("unknown payment method: " + s);
}

TripType BookingSystem::parseTripType(const std::string& s) {
    return s == "EXPRESS" ? TripType::EXPRESS : TripType::NORMAL;
}

// ---- Authentication --------------------------------------------------------

static bool isStrongPassword(const std::string& p) {
    if (p.size() < 8) return false;
    bool hasDigit = false, hasAlpha = false, hasSpecial = false;
    for (char c : p) {
        if (std::isdigit(static_cast<unsigned char>(c))) hasDigit = true;
        else if (std::isalpha(static_cast<unsigned char>(c))) hasAlpha = true;
        else hasSpecial = true;
    }
    // Reject obvious dictionary passwords.
    std::string lower = p;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    if (lower == "password") return false;
    return hasDigit && hasAlpha && hasSpecial;
}

std::string BookingSystem::registerUser(const std::string& email,
                                        const std::string& fullName,
                                        const std::string& phone,
                                        const std::string& password) {
    if (!isStrongPassword(password)) return "WEAK_PASSWORD";
    if (users_.count(email))         return "EMAIL_TAKEN";

    User u;
    u.email = email;
    u.fullName = fullName;
    u.phone = phone;
    u.passwordHash = password; // demo only
    users_[email] = u;
    return "REGISTRATION_SUCCESS";
}

std::string BookingSystem::login(const std::string& email,
                                 const std::string& password) {
    auto it = users_.find(email);
    if (it == users_.end()) return "INVALID_CREDENTIALS";
    User& u = it->second;
    if (u.locked) return "ACCOUNT_LOCKED";
    if (u.passwordHash != password) {
        if (++u.failedAttempts >= 5) {
            u.locked = true;
            return "ACCOUNT_LOCKED";
        }
        return "INVALID_CREDENTIALS";
    }
    u.failedAttempts = 0;
    sessions_[email] = true;
    return "LOGIN_SUCCESS";
}

bool BookingSystem::isLoggedIn(const std::string& email) const {
    auto it = sessions_.find(email);
    return it != sessions_.end() && it->second;
}

// ---- Trip management ------------------------------------------------------

void BookingSystem::addTrip(const Trip& trip) { trips_[trip.id] = trip; }

std::vector<Trip> BookingSystem::searchTrips(const std::string& origin,
                                             const std::string& destination,
                                             const std::string& date) const {
    std::vector<Trip> hits;
    for (const auto& kv : trips_) {
        const Trip& t = kv.second;
        if (t.origin == origin && t.destination == destination && t.date == date) {
            hits.push_back(t);
        }
    }
    return hits;
}

const Trip* BookingSystem::findTrip(const std::string& tripId) const {
    auto it = trips_.find(tripId);
    return it == trips_.end() ? nullptr : &it->second;
}

Trip* BookingSystem::findTripMutable(const std::string& tripId) {
    auto it = trips_.find(tripId);
    return it == trips_.end() ? nullptr : &it->second;
}

Seat* BookingSystem::findSeat(Trip& trip, const std::string& label) {
    for (auto& s : trip.layout.seats) {
        if (s.label == label) return &s;
    }
    return nullptr;
}

const Seat* BookingSystem::findSeat(const Trip& trip, const std::string& label) const {
    for (const auto& s : trip.layout.seats) {
        if (s.label == label) return &s;
    }
    return nullptr;
}

// ---- Booking --------------------------------------------------------------

std::string BookingSystem::bookSeat(const std::string& email,
                                    const std::string& tripId,
                                    const std::string& seatLabel) {
    if (!isLoggedIn(email)) return "AUTH_REQUIRED";

    Trip* trip = findTripMutable(tripId);
    if (!trip) return "TRIP_NOT_FOUND";

    Seat* seat = findSeat(*trip, seatLabel);
    if (!seat) return "SEAT_NOT_FOUND";
    if (seat->isOccupied) return "SEAT_UNAVAILABLE";

    seat->isOccupied = true;

    Booking b;
    std::ostringstream id;
    id << "BK-" << std::setw(4) << std::setfill('0') << nextBookingSeq_++;
    b.id = id.str();
    b.userEmail = email;
    b.tripId = tripId;
    b.seatLabel = seatLabel;
    b.status = BookingStatus::RESERVED;
    bookings_[b.id] = b;
    return b.id;
}

std::string BookingSystem::pay(const std::string& bookingId,
                               int amountUgx,
                               PaymentMethod method,
                               bool gatewayApproves) {
    Booking* b = findBooking(bookingId);
    if (!b) return "BOOKING_NOT_FOUND";
    const Trip* trip = findTrip(b->tripId);
    if (!trip) return "TRIP_NOT_FOUND";
    if (amountUgx < trip->fareUgx) return "INSUFFICIENT_AMOUNT";

    if (method == PaymentMethod::CASH_ON_BOARDING) {
        return selectCashOnBoarding(bookingId);
    }
    if (!gatewayApproves) {
        b->status = BookingStatus::RESERVED_UNPAID;
        return "PAYMENT_FAILED";
    }
    b->status = BookingStatus::CONFIRMED;
    b->method = method;
    return "PAYMENT_SUCCESS";
}

std::string BookingSystem::selectCashOnBoarding(const std::string& bookingId) {
    Booking* b = findBooking(bookingId);
    if (!b) return "BOOKING_NOT_FOUND";
    b->status = BookingStatus::RESERVED_UNPAID;
    b->method = PaymentMethod::CASH_ON_BOARDING;
    return "AWAITING_BOARDING_PAYMENT";
}

std::string BookingSystem::cancelBooking(const std::string& bookingId,
                                         bool initiatedBySystem) {
    Booking* b = findBooking(bookingId);
    if (!b) return "BOOKING_NOT_FOUND";

    // Per the case study, a paid (CONFIRMED) booking may not be cancelled
    // by either party, including for CASH_ON_BOARDING once it has been paid
    // at boarding.
    if (b->status == BookingStatus::CONFIRMED) {
        return "CANNOT_CANCEL_PAID_BOOKING";
    }

    Trip* trip = findTripMutable(b->tripId);
    if (trip) {
        if (Seat* s = findSeat(*trip, b->seatLabel)) {
            s->isOccupied = false;
        }
    }
    b->status = BookingStatus::CANCELLED;
    return initiatedBySystem ? "AUTO_CANCELLED_NO_SHOW" : "CANCELLATION_SUCCESS";
}

// Parse "YYYY-MM-DD HH:MM" into minutes-since-epoch (rough, deterministic).
static long long parseIsoMinutes(const std::string& iso) {
    static const std::regex rx(R"((\d{4})-(\d{2})-(\d{2})[ T](\d{2}):(\d{2}))");
    std::smatch m;
    if (!std::regex_search(iso, m, rx))
        throw std::invalid_argument("bad timestamp: " + iso);
    long long y = std::stoll(m[1]);
    long long mo = std::stoll(m[2]);
    long long d = std::stoll(m[3]);
    long long h = std::stoll(m[4]);
    long long mi = std::stoll(m[5]);
    // Days since a notional epoch (Jan 1, 2000) approximated as 365.25 days/yr.
    long long days = (y - 2000) * 365 + (y - 2000) / 4 + (mo - 1) * 30 + (d - 1);
    return days * 24 * 60 + h * 60 + mi;
}

int BookingSystem::runAutoCancellation(const std::string& nowIso) {
    const long long now = parseIsoMinutes(nowIso);
    int cancelled = 0;
    for (auto& kv : bookings_) {
        Booking& b = kv.second;
        if (b.status != BookingStatus::RESERVED_UNPAID &&
            b.status != BookingStatus::RESERVED) continue;

        const Trip* trip = findTrip(b.tripId);
        if (!trip) continue;

        // Customer already at the gate? leave the booking alone.
        auto ci = checkedIn_.find(b.id);
        if (ci != checkedIn_.end() && ci->second) continue;

        const long long depart = parseIsoMinutes(trip->date + " " + trip->departure);
        const long long minutesLeft = depart - now;
        if (minutesLeft >= 0 && minutesLeft <= 60) {
            cancelBooking(b.id, true);
            ++cancelled;
        }
    }
    return cancelled;
}

Booking* BookingSystem::findBooking(const std::string& bookingId) {
    auto it = bookings_.find(bookingId);
    return it == bookings_.end() ? nullptr : &it->second;
}

const Booking* BookingSystem::findBooking(const std::string& bookingId) const {
    auto it = bookings_.find(bookingId);
    return it == bookings_.end() ? nullptr : &it->second;
}

void BookingSystem::setCheckedIn(const std::string& bookingId, bool checkedIn) {
    checkedIn_[bookingId] = checkedIn;
}

} // namespace trinity
