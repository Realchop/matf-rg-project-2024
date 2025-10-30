#ifndef MAINCONTROLLER_HPP
#define MAINCONTROLLER_HPP

#include <engine/core/Engine.hpp>
#include <engine/graphics/Bloom.hpp>

namespace app {
class MainController final : public engine::core::Controller {

public:
    void window_resize(int width, int height);

private:
    void setup_grass();

    void setup_bloom();

    void initialize() override;

    void terminate() override;

    bool loop() override;

    void poll_events() override;

    void animate_pumpkins();

    void update() override;

    void begin_draw() override;

    void prep_draw_shader(engine::resources::Shader *shader);

    void draw() override;

    void draw_house(engine::resources::Shader *shader);

    void draw_grass(engine::resources::Shader *shader);

    void draw_pumpkins(engine::resources::Shader *shader);

    void end_draw() override;

    void draw_skybox();

    bool m_cursor_enabled{false};
    bool m_gui_enabled{false};

    bool m_animating{false};
    float m_animating_direction{1.f};
    float m_animation_time{0.f};
    float m_pumpkin_exposure{1.f};
    float m_pumpkin_gamma{.47f};
    float m_pumpkin_scale{1.f};
    float m_pumpkin_color_intensity{1.f};

    float m_x_offset{0.f};
    float m_z_offset{0.f};
    float m_exposure{1.f};
    float m_gamma{.47f};

    std::unique_ptr<engine::graphics::Bloom> m_bloom;

    float m_dir_light_intesity{1.f};
};
}

#endif //MAINCONTROLLER_HPP
