#pragma once
#include <string>
#include <vector>
#include "../model/Item.h"

namespace view {
    class IView {
    public:
        virtual ~IView() = default;
        virtual void showMainMenu() = 0;
        virtual int getMenuChoice() = 0;
        virtual std::string getItemNameInput() = 0;
        virtual int getIdInput() = 0;
        virtual void showItems(const std::vector<model::Item>& items) = 0;
        virtual void showMessage(const std::string& msg) = 0;
    };
}
