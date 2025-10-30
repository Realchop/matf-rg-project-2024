#include "CameraController.hpp"
#include <engine/graphics/GraphicsController.hpp>

namespace app {
void CameraController::initialize() {
    auto camera = engine::core::Controller::get<engine::graphics::GraphicsController>()->camera();
    camera->Position.x = -12.684f;
    camera->Position.y = 7.363f;
    camera->Position.z = 42.948f;
    camera->Front.x = 0.286f;
    camera->Front.y = -0.161f;
    camera->Front.z = -0.944f;
    camera->Yaw = -73.856f;
    camera->Pitch = -9.299f;
    camera->Up.x = 0.846f;

    camera->MovementSpeed *= 7;
}

bool CameraController::loop() {
    return true;
}

void CameraController::poll_events(){};

void CameraController::update() {
    auto platform = engine::core::Controller::get<engine::platform::PlatformController>();
    auto camera = engine::core::Controller::get<engine::graphics::GraphicsController>()->camera();
    float dt = platform->dt();
    if (platform->key(engine::platform::KEY_W)
                .state() == engine::platform::Key::State::Pressed) {
        camera->move_camera(engine::graphics::Camera::Movement::FORWARD, dt);
                }
    if (platform->key(engine::platform::KEY_S)
                .state() == engine::platform::Key::State::Pressed) {
        camera->move_camera(engine::graphics::Camera::Movement::BACKWARD, dt);
                }
    if (platform->key(engine::platform::KEY_A)
                .state() == engine::platform::Key::State::Pressed) {
        camera->move_camera(engine::graphics::Camera::Movement::LEFT, dt);
                }
    if (platform->key(engine::platform::KEY_D)
                .state() == engine::platform::Key::State::Pressed) {
        camera->move_camera(engine::graphics::Camera::Movement::RIGHT, dt);
                }
    if (!m_first_frame) {
        auto mouse = platform->mouse();
        camera->rotate_camera(mouse.dx, mouse.dy);
        camera->zoom(mouse.scroll);
    }
    else m_first_frame = false;
};

void CameraController::begin_draw(){};

void CameraController::draw(){};

void CameraController::end_draw(){};
}
