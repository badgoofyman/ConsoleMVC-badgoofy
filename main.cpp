#include "controller/AppController.h"
#include "model/ItemModel.h"
#include "view/ConsoleView.h"
#include <memory>

#ifdef _DEBUG
int RunAllTests(int argc, char** argv);
#endif

int main(int argc, char** argv) {
#ifdef _DEBUG
    return RunAllTests(argc, argv);
#else
    auto model = std::make_shared<model::ItemModel>();
    auto view  = std::make_shared<view::ConsoleView>();
    controller::AppController app(model, view);
    app.run();
    return 0;
#endif
}
