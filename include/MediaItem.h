#pragma once
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>
#include <utility>

class MediaItem {
private:
    int id;
    std::string title;
    bool checkedOut;
public:
    MediaItem(int id, std::string title, bool checkedOut = false)
        : id(id), title(std::move(title)), checkedOut(checkedOut) {}

    virtual ~MediaItem() = default;

    virtual void displayDetails(std::ostream& os) const = 0;
    virtual double calculateLateFee(int dayslate) const = 0;
    virtual std::unique_ptr<MediaItem> clone() const = 0;
    virtual std::string typeName() const = 0;
    virtual std::vector<std::string> extraFields() const = 0;

    const std::string& getTitle() const { return title; }
    void setId(int id) { this->id = id; }
    int  getId() const { return id; }
    bool isCheckedOut() const { return checkedOut; }
    void setCheckedOut(bool value) { checkedOut = value; }

    std::string serialize() const;
    bool operator==(const MediaItem& other) const;
    bool operator!=(const MediaItem& other) const;

protected:
    MediaItem(const MediaItem&) = default;
    MediaItem& operator=(const MediaItem&) = delete;
};

std::ostream& operator<<(std::ostream& os, const MediaItem& item);