#pragma once
#include "IView.h"

namespace view {
    class ConsoleView : public IView {
    public:
        void showMainMenu() override;
        int getMenuChoice() override;
        std::string getItemNameInput() override;
        int getIdInput() override;
        void showItems(const std::vector<model::Item>& items) override;
        void showMessage(const std::string& msg) override;
    };
}
