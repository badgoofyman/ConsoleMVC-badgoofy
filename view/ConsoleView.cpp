#include "ConsoleView.h"
#include <iostream>
#include <iomanip>

namespace view {
    void ConsoleView::showMainMenu() {
        std::cout << "\n=============================\n";
        std::cout << "     ConsoleMVC Demo\n";
        std::cout << "=============================\n";
        std::cout << "  [1] 아이템 등록\n";
        std::cout << "  [2] 목록 조회\n";
        std::cout << "  [3] 아이템 삭제\n";
        std::cout << "  [0] 종료\n";
        std::cout << "-----------------------------\n";
        std::cout << "선택: ";
    }

    int ConsoleView::getMenuChoice() {
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        return choice;
    }

    std::string ConsoleView::getItemNameInput() {
        std::cout << "아이템 이름 입력: ";
        std::string name;
        std::getline(std::cin, name);
        return name;
    }

    int ConsoleView::getIdInput() {
        std::cout << "삭제할 아이템 ID 입력: ";
        int id;
        std::cin >> id;
        std::cin.ignore();
        return id;
    }

    void ConsoleView::showItems(const std::vector<model::Item>& items) {
        if (items.empty()) {
            std::cout << "  (등록된 아이템 없음)\n";
            return;
        }
        std::cout << "\n  ID  | 이름\n";
        std::cout << "  ----+--------------------\n";
        for (const auto& item : items) {
            std::cout << "  " << std::setw(3) << item.id << " | " << item.name << "\n";
        }
    }

    void ConsoleView::showMessage(const std::string& msg) {
        std::cout << "  >> " << msg << "\n";
    }
}
