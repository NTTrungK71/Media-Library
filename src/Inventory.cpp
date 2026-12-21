#include "Inventory.h"
#include <algorithm>
#include <cctype>

namespace {
// Đổi chuỗi sang chữ thường (hàm chỉ dùng nội bộ trong file này)
std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}
}  // namespace

int Inventory::add(std::unique_ptr<MediaItem> item) {
    if (!item) return -1;
    if (item->getId() <= 0 || findById(item->getId()) != nullptr) {
        item->setId(nextId_);
    }
    nextId_ = std::max(nextId_, item->getId() + 1);
    int id = item->getId();                // lấy id TRƯỚC khi std::move
    items_.push_back(std::move(item));
    return id;
}

bool Inventory::remove(int id) {
    auto it = std::find_if(items_.begin(), items_.end(),
        [id](const std::unique_ptr<MediaItem>& p) { return p->getId() == id; });
    if (it == items_.end()) return false;
    items_.erase(it);                      // unique_ptr tự giải phóng đối tượng
    return true;
}

MediaItem* Inventory::findById(int id) {
    for (auto& p : items_) {
        if (p->getId() == id) return p.get();
    }
    return nullptr;
}

const MediaItem* Inventory::findById(int id) const {
    for (const auto& p : items_) {
        if (p->getId() == id) return p.get();
    }
    return nullptr;
}

std::vector<const MediaItem*> Inventory::search(const std::string& keyword) const {
    std::vector<const MediaItem*> result;
    const std::string key = toLower(keyword);
    if (key.empty()) return result;        // từ khóa rỗng: không trả gì cả

    for (const auto& p : items_) {
        bool hit = toLower(p->getTitle()).find(key) != std::string::npos;
        for (const auto& field : p->extraFields()) {
            if (!hit && toLower(field).find(key) != std::string::npos) hit = true;
        }
        if (hit) result.push_back(p.get());
    }
    return result;
}

bool Inventory::checkOut(int id) {
    MediaItem* item = findById(id);
    if (!item || item->isCheckedOut()) return false;
    item->setCheckedOut(true);
    return true;
}

bool Inventory::checkIn(int id) {
    MediaItem* item = findById(id);
    if (!item || !item->isCheckedOut()) return false;
    item->setCheckedOut(false);
    return true;
}