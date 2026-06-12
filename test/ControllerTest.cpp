#include <gmock/gmock.h>
#include "MockItemModel.h"
#include "MockView.h"
#include "../controller/AppController.h"

using namespace testing;
using namespace model;
using namespace test;

class AppControllerTest : public Test {
protected:
    std::shared_ptr<MockItemModel> mockModel;
    std::shared_ptr<MockView> mockView;
    std::unique_ptr<controller::AppController> controller;

    void SetUp() override {
        mockModel = std::make_shared<MockItemModel>();
        mockView  = std::make_shared<MockView>();
        controller = std::make_unique<controller::AppController>(mockModel, mockView);
    }
};

TEST_F(AppControllerTest, handleAdd_RegistersItem_WhenValidNameGiven) {
    EXPECT_CALL(*mockView, getItemNameInput()).WillOnce(Return("웨이퍼-A"));
    EXPECT_CALL(*mockModel, add("웨이퍼-A")).WillOnce(Return(Item{1, "웨이퍼-A"}));
    EXPECT_CALL(*mockView, showMessage(HasSubstr("웨이퍼-A"))).Times(1);

    controller->handleAdd();
}

TEST_F(AppControllerTest, handleAdd_ShowsError_WhenEmptyNameGiven) {
    EXPECT_CALL(*mockView, getItemNameInput()).WillOnce(Return(""));
    EXPECT_CALL(*mockModel, add(_)).Times(0);
    EXPECT_CALL(*mockView, showMessage(HasSubstr("입력"))).Times(1);

    controller->handleAdd();
}

TEST_F(AppControllerTest, handleList_ShowsAllItems) {
    std::vector<Item> items = { {1, "웨이퍼-A"}, {2, "웨이퍼-B"} };
    EXPECT_CALL(*mockModel, getAll()).WillOnce(Return(items));
    EXPECT_CALL(*mockView, showItems(SizeIs(2))).Times(1);

    controller->handleList();
}

TEST_F(AppControllerTest, handleRemove_RemovesItem_WhenIdExists) {
    EXPECT_CALL(*mockView, getIdInput()).WillOnce(Return(1));
    EXPECT_CALL(*mockModel, remove(1)).WillOnce(Return(true));
    EXPECT_CALL(*mockView, showMessage(HasSubstr("삭제 완료"))).Times(1);

    controller->handleRemove();
}

TEST_F(AppControllerTest, handleRemove_ShowsError_WhenIdNotFound) {
    EXPECT_CALL(*mockView, getIdInput()).WillOnce(Return(99));
    EXPECT_CALL(*mockModel, remove(99)).WillOnce(Return(false));
    EXPECT_CALL(*mockView, showMessage(HasSubstr("찾을 수 없습니다"))).Times(1);

    controller->handleRemove();
}

TEST_F(AppControllerTest, run_ExitsImmediately_WhenChoice0) {
    EXPECT_CALL(*mockView, showMainMenu()).Times(1);
    EXPECT_CALL(*mockView, getMenuChoice()).WillOnce(Return(0));
    EXPECT_CALL(*mockView, showMessage(HasSubstr("종료"))).Times(1);
    EXPECT_CALL(*mockModel, add(_)).Times(0);
    EXPECT_CALL(*mockModel, getAll()).Times(0);

    controller->run();
}

int RunAllTests(int argc, char** argv) {
    InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
