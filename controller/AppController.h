#pragma once
#include "../model/IItemModel.h"
#include "../view/IView.h"
#include <memory>

namespace controller {
    class AppController {
    public:
        AppController(std::shared_ptr<model::IItemModel> model,
                      std::shared_ptr<view::IView> view);

        void run();
        void handleAdd();
        void handleList();
        void handleRemove();

    private:
        std::shared_ptr<model::IItemModel> model_;
        std::shared_ptr<view::IView> view_;
    };
}
