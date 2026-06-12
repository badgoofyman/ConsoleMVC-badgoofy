#pragma once
#include <vector>
#include <optional>
#include <string>
#include "Item.h"

namespace model {
    class IItemModel {
    public:
        virtual ~IItemModel() = default;
        virtual Item add(const std::string& name) = 0;
        virtual std::vector<Item> getAll() const = 0;
        virtual std::optional<Item> findById(int id) const = 0;
        virtual bool remove(int id) = 0;
    };
}
