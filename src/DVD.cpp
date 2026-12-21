#include "DVD.h"
#include <ostream>
#include <utility>

DVD::DVD(int id, std::string title, int runtimeMinutes, std::string rating, bool checkedOut)
    : MediaItem(id, std::move(title), checkedOut), runtimeMinutes(runtimeMinutes), rating(std::move(rating)) {}

void DVD::displayDetails(std::ostream& os) const {
    os << "[DVD #" << getId() << "] " << getTitle()
       << (isCheckedOut() ? " (Checked out)" : " (Available)") << "\n"
       << "    Runtime: " << runtimeMinutes << " min | Rating: " << rating;
}

double DVD::calculateLateFee(int daysLate) const {
    const double feePerDay = 1.00; // Example late fee per day
    return (daysLate > 0) ? daysLate * feePerDay : 0.0;
}

std::unique_ptr<MediaItem> DVD::clone() const {
    return std::make_unique<DVD>(*this);
}


