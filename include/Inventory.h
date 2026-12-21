#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>
#include "MediaItem.h"

class Inventory {
public:
    int add(std::unique_ptr<MediaItem> item);
    bool remove(int id);
    MediaItem* findById(int id);
    const MediaItem* findById(int id) const;
    std::size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    const std::vector<std::unique_ptr<MediaItem>>& items() const { return items_; }

    std::vector<const MediaItem*> search(const std::string& keyword) const;
    bool checkOut(int id);
    bool checkIn(int id);

private:
    std::vector<std::unique_ptr<MediaItem>> items_;
    int nextId_ = 1;
};