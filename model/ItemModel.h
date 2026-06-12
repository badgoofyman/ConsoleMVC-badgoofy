#pragma once
#include "IItemModel.h"
#include <vector>

namespace model {
    class ItemModel : public IItemModel {
    public:
        Item add(const std::string& name) override;
        std::vector<Item> getAll() const override;
        std::optional<Item> findById(int id) const override;
        bool remove(int id) override;

    private:
        std::vector<Item> items_;
        int nextId_ = 1;
    };
}
