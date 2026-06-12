#include "AppController.h"

namespace controller {
    AppController::AppController(std::shared_ptr<model::IItemModel> model,
                                 std::shared_ptr<view::IView> view)
        : model_(std::move(model)), view_(std::move(view)) {}

    void AppController::run() {
        int choice = -1;
        while (choice != 0) {
            view_->showMainMenu();
            choice = view_->getMenuChoice();
            switch (choice) {
            case 1: handleAdd();    break;
            case 2: handleList();   break;
            case 3: handleRemove(); break;
            case 0: view_->showMessage("시스템을 종료합니다."); break;
            default: view_->showMessage("잘못된 입력입니다. 다시 선택하세요."); break;
            }
        }
    }

    void AppController::handleAdd() {
        std::string name = view_->getItemNameInput();
        if (name.empty()) {
            view_->showMessage("이름을 입력해야 합니다.");
            return;
        }
        model::Item created = model_->add(name);
        view_->showMessage("등록 완료: [ID=" + std::to_string(created.id) + "] " + created.name);
    }

    void AppController::handleList() {
        auto items = model_->getAll();
        view_->showItems(items);
    }

    void AppController::handleRemove() {
        int id = view_->getIdInput();
        if (model_->remove(id)) {
            view_->showMessage("삭제 완료: ID=" + std::to_string(id));
        } else {
            view_->showMessage("해당 ID의 아이템을 찾을 수 없습니다: " + std::to_string(id));
        }
    }
}
