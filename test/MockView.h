#pragma once
#include <gmock/gmock.h>
#include "../view/IView.h"

namespace test {
    class MockView : public view::IView {
    public:
        MOCK_METHOD(void, showMainMenu, (), (override));
        MOCK_METHOD(int, getMenuChoice, (), (override));
        MOCK_METHOD(std::string, getItemNameInput, (), (override));
        MOCK_METHOD(int, getIdInput, (), (override));
        MOCK_METHOD(void, showItems, (const std::vector<model::Item>& items), (override));
        MOCK_METHOD(void, showMessage, (const std::string& msg), (override));
    };
}
