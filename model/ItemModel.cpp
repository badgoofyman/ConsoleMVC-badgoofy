#include "ItemModel.h"
#include <algorithm>

namespace model {
    Item ItemModel::add(const std::string& name) {
        Item item{ nextId_++, name };
        items_.push_back(item);
        return item;
    }

    std::vector<Item> ItemModel::getAll() const {
        return items_;
    }

    std::optional<Item> ItemModel::findById(int id) const {
        auto it = std::find_if(items_.begin(), items_.end(),
            [id](const Item& item) { return item.id == id; });
        if (it == items_.end()) return std::nullopt;
        return *it;
    }

    bool ItemModel::remove(int id) {
        auto it = std::find_if(items_.begin(), items_.end(),
            [id](const Item& item) { return item.id == id; });
        if (it == items_.end()) return false;
        items_.erase(it);
        return true;
    }
}
