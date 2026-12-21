#include "Book.h"
#include <ostream>
#include <utility>

Book::Book(int id, std::string title, std::string author, std::string isbn, bool checkedOut)
    : MediaItem(id, std::move(title), checkedOut), author(std::move(author)), isbn(std::move(isbn)) {}

void Book::displayDetails(std::ostream& os) const {
    os << "[BOOK #" << getId() << "] " << getTitle()
       << (isCheckedOut() ? " (Checked out)" : " (Available)") << "\n"
       << "    Author: " << author << " | ISBN: " << isbn;
}

double Book::calculateLateFee(int daysLate) const {

    const double feePerDay = 0.50; // Example late fee per day
    return (daysLate > 0) ? daysLate * feePerDay : 0.0;
}
std::unique_ptr<MediaItem> Book::clone() const {
    return std::make_unique<Book>(*this);
}

std::vector<std::string> Book::extraFields() const {
    return {author, isbn};
}