#pragma once
#include <gmock/gmock.h>
#include "../model/IItemModel.h"

namespace test {
    class MockItemModel : public model::IItemModel {
    public:
        MOCK_METHOD(model::Item, add, (const std::string& name), (override));
        MOCK_METHOD(std::vector<model::Item>, getAll, (), (const, override));
        MOCK_METHOD(std::optional<model::Item>, findById, (int id), (const, override));
        MOCK_METHOD(bool, remove, (int id), (override));
    };
}
