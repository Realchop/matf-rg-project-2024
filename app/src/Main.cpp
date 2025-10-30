#include "CameraController.hpp"
#include "MainController.hpp"
#include "GuiController.hpp"

#include <engine/core/Engine.hpp>

class MyApp final : public engine::core::App {
    void app_setup() override {
        auto main_controller = register_controller<app::MainController>();
        auto camera_controller = register_controller<app::CameraController>();
        auto gui_controller = register_controller<app::GuiController>();

        camera_controller->after(engine::core::Controller::get<engine::core::EngineControllersEnd>());
        main_controller->after(camera_controller);
        gui_controller->after(main_controller);
        gui_controller->set_enable(false);
    }
};

int main(int argc, char** argv) {
    return std::make_unique<MyApp>()->run(argc, argv);
}
