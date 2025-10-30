#include "GuiController.hpp"

#include <imgui.h>

namespace app {

void GuiController::update_value(std::string name, float value) {
    m_kvs.insert_or_assign(name, value);
}

void GuiController::initialize() {
    m_graphics = engine::graphics::GraphicsController::get<engine::graphics::GraphicsController>();
}

bool GuiController::loop() {
    return true;
}

void GuiController::poll_events(){};

void GuiController::update() {
    auto graphics = engine::graphics::GraphicsController::get<engine::graphics::GraphicsController>();
    auto gui = get<app::GuiController>();

    auto x = graphics->camera()->Position.x;
    auto y = graphics->camera()->Position.y;
    auto z = graphics->camera()->Position.z;
    gui->update_value("camera.x", x);
    gui->update_value("camera.y", y);
    gui->update_value("camera.z", z);

    x = graphics->camera()->Front.x;
    y = graphics->camera()->Front.y;
    z = graphics->camera()->Front.z;
    gui->update_value("look.x", x);
    gui->update_value("look.y", y);
    gui->update_value("look.z", z);

    x = graphics->camera()->Yaw;
    y = graphics->camera()->Pitch;
    z = graphics->camera()->Up.x;
    gui->update_value("Yaw", x);
    gui->update_value("Pitch", y);
    gui->update_value("Up", z);
};

void GuiController::begin_draw() {
    m_graphics->begin_gui();
};

void GuiController::draw() {
    ImGui::Begin("Params:");
    for (auto &kv : m_kvs) {
        ImGui::Text("%s: %f", kv.first.c_str(), kv.second);
    }
    ImGui::End();
};

void GuiController::end_draw() {
    m_graphics->end_gui();
    get<engine::platform::PlatformController>()->swap_buffers();
};

}
