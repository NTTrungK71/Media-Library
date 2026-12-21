#pragma once
#include "MediaItem.h"

class Book : public MediaItem {
private:
    std::string author;
    std::string isbn;
public:
    Book(int id, std::string title, std::string author, std::string isbn, bool checkedOut = false);
    void displayDetails(std::ostream& os) const override;
    double calculateLateFee(int daysLate) const override;
    std::unique_ptr<MediaItem> clone() const override;
    std::string typeName() const override { return "BOOK"; }
    std::vector<std::string> extraFields() const override;

    const std::string& getAuthor() const { return author; }
    const std::string& getIsbn() const { return isbn; }
};