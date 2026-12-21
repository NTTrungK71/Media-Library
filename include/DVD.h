#pragma once
#include "MediaItem.h"

class DVD : public MediaItem {
private:
    int runtimeMinutes;
    std::string rating;
public:
    DVD(int id, std::string title, int runtimeMinutes, std::string rating, bool checkedOut = false);

    void displayDetails(std::ostream& os) const override;
    double calculateLateFee(int daysLate) const override;
    std::unique_ptr<MediaItem> clone() const override;
    std::string typeName() const override { return "DVD"; }
    std::vector<std::string> extraFields() const override { return {std::to_string(runtimeMinutes), rating}; }

    int getRuntimeMinutes() const { return runtimeMinutes; }
    const std::string& getRating() const { return rating; }
};