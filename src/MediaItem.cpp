#include "MediaItem.h"
#include <ostream>
#include <sstream>

std::string MediaItem::serialize() const {
    std::ostringstream oss;
    oss << typeName() << '|' << id << '|' << title << '|' << (checkedOut ? 1 : 0);
    for (const auto& field : extraFields()) {
        oss << '|' << field;
    }
    return oss.str();
}

bool MediaItem::operator==(const MediaItem& other) const {
    return typeName() == other.typeName() && id == other.id;
}

bool MediaItem::operator!=(const MediaItem& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const MediaItem& item) {
    item.displayDetails(os);
    return os;
}