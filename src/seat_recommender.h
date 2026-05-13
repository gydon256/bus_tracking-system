// seat_recommender.h
// AI-powered seat recommendation for Trinity Travels Bus Company
// SCS 2204 Software Engineering Group Assignment

#ifndef TRINITY_SEAT_RECOMMENDER_H
#define TRINITY_SEAT_RECOMMENDER_H

#include <string>
#include <vector>
#include <cstddef>

namespace trinity {

enum class ComfortZone { FRONT, MIDDLE, BACK, ANY };

struct Seat {
    int row;             // 1-indexed row, 1 == nearest to front/door
    int col;             // 0-indexed column
    std::string label;   // e.g. "12A"
    bool isWindow;
    bool isAisle;
    bool isOccupied;
};

struct BusLayout {
    int rows;
    int cols;
    bool doorAtFront;
    std::vector<Seat> seats; // row-major: seats[r*cols + c]
};

struct Preferences {
    bool windowPreferred       = true;
    ComfortZone comfortZone    = ComfortZone::ANY;
    bool preferLowOccupancy    = true;
    bool preferQuickExit       = false;
};

struct Recommendation {
    Seat seat;
    double score;
    std::string explanation;
};

// Factory helper to build a fresh layout with the given dimensions.
// Convention: column 0 and column (cols-1) are window seats; aisle seats
// are columns adjacent to the central aisle ((cols/2 - 1) and (cols/2)).
BusLayout makeBusLayout(int rows, int cols, bool doorAtFront = true);

// Mark a percentage [0..1] of randomly chosen seats as occupied.
void randomlyOccupy(BusLayout& layout, double fraction, unsigned seed = 42);

class SeatRecommender {
public:
    // Weights are public so step definitions / tests can tune them.
    struct Weights {
        double window           = 3.0;
        double comfortZone      = 2.5;
        double occupancy        = 2.0;
        double doorProximity    = 1.5;
    };

    explicit SeatRecommender(Weights w = {}) : weights_(w) {}

    // Returns the top-N free seats ranked by the weighted score.
    // The returned vector is empty when there are no free seats.
    std::vector<Recommendation>
    recommend(const BusLayout& layout,
              const Preferences& prefs,
              std::size_t topN = 3) const;

    // Score a single seat (exposed for testing).
    double scoreSeat(const Seat& seat,
                     const BusLayout& layout,
                     const Preferences& prefs,
                     std::string* explanation = nullptr) const;

    const Weights& weights() const { return weights_; }
    void setWeights(const Weights& w) { weights_ = w; }

private:
    Weights weights_;

    int neighbourOccupancy(const Seat& seat, const BusLayout& layout) const;
    ComfortZone zoneOfRow(int row, int totalRows) const;
};

const char* toString(ComfortZone z);
ComfortZone parseComfortZone(const std::string& s);

} // namespace trinity

#endif // TRINITY_SEAT_RECOMMENDER_H
