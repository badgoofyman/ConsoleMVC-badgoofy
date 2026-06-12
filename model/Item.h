#pragma once
#include <string>

namespace model {
    struct Item {
        int id;
        std::string name;

        bool operator==(const Item& other) const {
            return id == other.id && name == other.name;
        }
    };
}
