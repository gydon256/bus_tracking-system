// seat_recommender.cpp
// AI-powered seat recommendation for Trinity Travels Bus Company.
//
// Scoring model (weighted sum, higher is better):
//   score =  W_window        * windowMatch
//          + W_comfortZone   * zoneMatch
//          + W_occupancy     * (1 - neighbourOccupancy/8)
//          + W_doorProximity * doorProximityScore
//
// All sub-scores are normalised into [0,1] so the weights directly control
// their relative importance. The function is deterministic and explainable:
// every recommendation comes back with a short natural-language reason.

#include "seat_recommender.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <sstream>

namespace trinity {

const char* toString(ComfortZone z) {
    switch (z) {
        case ComfortZone::FRONT:  return "FRONT";
        case ComfortZone::MIDDLE: return "MIDDLE";
        case ComfortZone::BACK:   return "BACK";
        case ComfortZone::ANY:    return "ANY";
    }
    return "ANY";
}

ComfortZone parseComfortZone(const std::string& s) {
    if (s == "FRONT")  return ComfortZone::FRONT;
    if (s == "MIDDLE") return ComfortZone::MIDDLE;
    if (s == "BACK")   return ComfortZone::BACK;
    return ComfortZone::ANY;
}

static char colLetter(int col) {
    return static_cast<char>('A' + col);
}

BusLayout makeBusLayout(int rows, int cols, bool doorAtFront) {
    BusLayout layout;
    layout.rows = rows;
    layout.cols = cols;
    layout.doorAtFront = doorAtFront;
    layout.seats.reserve(static_cast<std::size_t>(rows) * cols);

    const int leftAisle  = cols / 2 - 1;
    const int rightAisle = cols / 2;

    for (int r = 1; r <= rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            Seat s;
            s.row = r;
            s.col = c;
            std::ostringstream lbl;
            lbl << r << colLetter(c);
            s.label = lbl.str();
            s.isWindow = (c == 0 || c == cols - 1);
            s.isAisle  = (c == leftAisle || c == rightAisle);
            s.isOccupied = false;
            layout.seats.push_back(s);
        }
    }
    return layout;
}

void randomlyOccupy(BusLayout& layout, double fraction, unsigned seed) {
    fraction = std::max(0.0, std::min(1.0, fraction));
    const std::size_t n = layout.seats.size();
    const std::size_t target = static_cast<std::size_t>(n * fraction);

    std::vector<std::size_t> indices(n);
    for (std::size_t i = 0; i < n; ++i) indices[i] = i;

    std::mt19937 rng(seed);
    std::shuffle(indices.begin(), indices.end(), rng);
    for (std::size_t i = 0; i < target; ++i) {
        layout.seats[indices[i]].isOccupied = true;
    }
}

ComfortZone SeatRecommender::zoneOfRow(int row, int totalRows) const {
    // Split the bus into three roughly equal zones.
    const double r = static_cast<double>(row - 1) / std::max(1, totalRows - 1);
    if (r < 1.0 / 3.0)  return ComfortZone::FRONT;
    if (r < 2.0 / 3.0)  return ComfortZone::MIDDLE;
    return ComfortZone::BACK;
}

int SeatRecommender::neighbourOccupancy(const Seat& seat, const BusLayout& layout) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            int nr = seat.row + dr;       // 1-indexed
            int nc = seat.col + dc;       // 0-indexed
            if (nr < 1 || nr > layout.rows) continue;
            if (nc < 0 || nc >= layout.cols) continue;
            const Seat& n = layout.seats[(nr - 1) * layout.cols + nc];
            if (n.isOccupied) ++count;
        }
    }
    return count; // 0..8
}

double SeatRecommender::scoreSeat(const Seat& seat,
                                  const BusLayout& layout,
                                  const Preferences& prefs,
                                  std::string* explanation) const {
    if (seat.isOccupied) {
        if (explanation) *explanation = "seat is occupied";
        return -1.0;
    }

    // 1. Window preference: 1.0 if window pref met, 0.0 otherwise.
    double windowSub = prefs.windowPreferred
                        ? (seat.isWindow ? 1.0 : 0.0)
                        : (seat.isWindow ? 0.0 : 0.6); // mild bonus for aisle
    if (!prefs.windowPreferred && seat.isAisle) windowSub = 1.0;

    // 2. Comfort zone match.
    const ComfortZone z = zoneOfRow(seat.row, layout.rows);
    double zoneSub = 0.5; // neutral when ANY
    if (prefs.comfortZone != ComfortZone::ANY) {
        zoneSub = (z == prefs.comfortZone) ? 1.0 : 0.0;
    }

    // 3. Neighbour occupancy: 8 = packed, 0 = empty around.
    const int occ = neighbourOccupancy(seat, layout);
    double occSub = 1.0 - (occ / 8.0); // empty = 1.0
    if (!prefs.preferLowOccupancy) occSub = 0.5; // indifferent

    // 4. Door proximity. Door is at front (row 1) when doorAtFront == true.
    const int doorRow = layout.doorAtFront ? 1 : layout.rows;
    const double dist = std::abs(seat.row - doorRow);
    const double maxDist = std::max(1, layout.rows - 1);
    double proximity = 1.0 - (dist / maxDist); // 1.0 == next to door
    double doorSub   = prefs.preferQuickExit ? proximity : 0.5;

    const Weights& w = weights_;
    const double total = w.window * windowSub
                       + w.comfortZone * zoneSub
                       + w.occupancy * occSub
                       + w.doorProximity * doorSub;

    if (explanation) {
        std::ostringstream os;
        os << "zone=" << toString(z)
           << ", window=" << (seat.isWindow ? "yes" : "no")
           << ", aisle="  << (seat.isAisle  ? "yes" : "no")
           << ", neighbours_occupied=" << occ << "/8"
           << ", door_distance=" << static_cast<int>(dist) << " rows"
           << ", score=" << total;
        *explanation = os.str();
    }
    return total;
}

std::vector<Recommendation>
SeatRecommender::recommend(const BusLayout& layout,
                           const Preferences& prefs,
                           std::size_t topN) const {
    std::vector<Recommendation> scored;
    scored.reserve(layout.seats.size());

    for (const Seat& s : layout.seats) {
        if (s.isOccupied) continue;
        std::string why;
        double sc = scoreSeat(s, layout, prefs, &why);
        if (sc < 0) continue;
        scored.push_back({s, sc, why});
    }

    std::sort(scored.begin(), scored.end(),
              [](const Recommendation& a, const Recommendation& b) {
                  if (a.score != b.score) return a.score > b.score;
                  // Tie-break: prefer lower row (closer to front) then label.
                  if (a.seat.row != b.seat.row) return a.seat.row < b.seat.row;
                  return a.seat.label < b.seat.label;
              });

    if (scored.size() > topN) scored.resize(topN);
    return scored;
}

} // namespace trinity
