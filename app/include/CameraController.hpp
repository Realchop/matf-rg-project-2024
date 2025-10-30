#ifndef CAMERA_CONTROLLER_HPP
#define CAMERA_CONTROLLER_HPP

#include <engine/core/Engine.hpp>

namespace app {
class CameraController final : public engine::core::Controller {

private:
    void initialize() override;

    bool loop() override;

    void poll_events() override;

    void update() override;

    void begin_draw() override;

    void draw() override;

    void end_draw() override;

    bool m_first_frame{true};

};

}

#endif //CAMERA_CONTROLLER_HPP
