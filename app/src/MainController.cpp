#include "MainController.hpp"
#include "MainEventObserver.hpp"

#include <GuiController.hpp>
#include <engine/graphics/Bloom.hpp>
#include <engine/graphics/GraphicsController.hpp>
#include <format>
#include <random>

namespace app {

void MainController::initialize() {
    engine::graphics::OpenGL::enable_depth_testing();
    engine::graphics::OpenGL::enable_blending();

    const auto platform = get<engine::platform::PlatformController>();
    platform->set_enable_cursor(m_cursor_enabled);
    platform->register_platform_event_observer(std::make_unique<Observer>());

    setup_grass();
    setup_bloom();
}

void MainController::setup_grass() {
    auto grass = get<engine::resources::ResourcesController>()->model("grass");
    glm::vec3 offsets[20000];

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> x_rand(-250.0f, 250.0f);
    std::uniform_real_distribution<float> z_rand(-200.0f, 150.0f);

    for (int i = 0; i < 20000; i++) {
        offsets[i] = glm::vec3(x_rand(gen), 0, z_rand(gen));
    }

    grass->make_instanced(offsets, 20000);
}

void MainController::setup_bloom() {
    const auto platform = get<engine::platform::PlatformController>();
    auto gaussian = get<engine::resources::ResourcesController>()->shader("gaussian_blur");
    auto bloom = get<engine::resources::ResourcesController>()->shader("bloom");

    m_bloom = std::make_unique<engine::graphics::Bloom>(
        platform->window()->width(),
        platform->window()->height(),
        gaussian,
        bloom,
        m_exposure,
        m_gamma);
}

void MainController::terminate() {
    m_bloom->terminate();
}

bool MainController::loop() {
    const auto platform = get<engine::platform::PlatformController>();
    if (platform->key(engine::platform::KeyId::KEY_ESCAPE).state() == engine::platform::Key::State::JustPressed) {
        return false;
    }
    return true;
}

void MainController::poll_events() {
    auto platform = get<engine::platform::PlatformController>();

    if (platform->key(engine::platform::KEY_G).state() == engine::platform::Key::State::JustPressed) {
        m_gui_enabled = !m_gui_enabled;
        get<app::GuiController>()->set_enable(m_gui_enabled);
    }

    if (platform->key(engine::platform::KEY_J).state() == engine::platform::Key::State::Pressed) {
        m_dir_light_intesity = std::clamp(m_dir_light_intesity+0.1f, 0.0f, 3.0f);
        if (m_gui_enabled) {
            auto gui = get<app::GuiController>();
            gui->update_value("Directional light intensity", m_dir_light_intesity);
        }
    }

    if (platform->key(engine::platform::KEY_K).state() == engine::platform::Key::State::Pressed) {
        m_dir_light_intesity = std::clamp(m_dir_light_intesity-0.1f, 0.0f, 3.0f);
        if (m_gui_enabled) {
            auto gui = get<app::GuiController>();
            gui->update_value("Directional light intensity", m_dir_light_intesity);
        }
    }

    if (platform->key(engine::platform::KEY_SPACE).state() == engine::platform::Key::State::JustPressed) {
        m_animating = !m_animating;
    }
}

void MainController::animate_pumpkins() {
    auto platform = get<engine::platform::PlatformController>();
    float dt = m_animating_direction * platform->dt();

    m_animation_time += dt;
    m_x_offset += dt / 100.f;
    m_z_offset += dt / 100.f;

    m_x_offset = std::max(m_x_offset, 0.0f);
    m_z_offset = std::max(m_x_offset, 0.0f);

    float target_exposure = 1.f;
    float target_gamma = -2.34f;
    float target_scale = 0.1f;
    float target_color_intensity = 1000000.f;
    m_pumpkin_exposure += (target_exposure - m_exposure) * dt / 2.5f;
    m_pumpkin_gamma += (target_gamma - m_gamma) * dt / 2.5f;
    m_pumpkin_scale += (target_scale - 1.f) * dt / 2.5f;
    m_pumpkin_color_intensity += (target_color_intensity - 1.f) * dt / 2.5f;

    if (m_animation_time >= 2.5f) {
        m_animating_direction = -1.f;
    }

    if (m_animation_time <= 0.f) {
        m_animating = false;
        m_animating_direction = 1.f;
        m_animation_time = 0.f;
        m_pumpkin_exposure = m_exposure;
        m_pumpkin_gamma = m_gamma;
        m_pumpkin_scale = 1.f;
        m_pumpkin_color_intensity = 1.f;
    }

    if (m_gui_enabled) {
        auto gui = get<app::GuiController>();
        gui->update_value("pumpkin_exposure", m_pumpkin_exposure);
        gui->update_value("pumpkin_gamma", m_pumpkin_exposure);
        gui->update_value("pumpkin_color_intensity", m_pumpkin_color_intensity);
    }
};

void MainController::update() {
    if (m_animating) animate_pumpkins();
};

void MainController::begin_draw() {
    m_bloom->before_draw();
}

void MainController::prep_draw_shader(engine::resources::Shader *shader) {
    auto graphics = get<engine::graphics::GraphicsController>();
    shader->use();
    shader->set_float("exposure", m_exposure);
    shader->set_float("gamma", m_gamma);

    shader->set_mat4("projection", graphics->projection_matrix());
    shader->set_mat4("view", graphics->camera()->view_matrix());
    shader->set_vec3("viewPos", graphics->camera()->Position);

    shader->set_bool("invertNormals", false);

    shader->set_int("point_light_count", 0);

    shader->set_vec3("dl.direction", glm::vec3(1.f, 1.f ,1.f));
    shader->set_vec3("dl.ambient", glm::vec3(.3f, .3f ,.3f)*m_dir_light_intesity);
    shader->set_vec3("dl.diffuse", glm::vec3(0.5f, 0.5f ,0.5f)*m_dir_light_intesity);
    shader->set_vec3("dl.specular", glm::vec3(0.6f, 0.6f ,0.6f)*m_dir_light_intesity);
};

void MainController::end_draw() {
    m_bloom->after_draw();
    if (!m_gui_enabled)
        get<engine::platform::PlatformController>()->swap_buffers();
};

void MainController::draw() {
    draw_skybox();
    auto shader = get<engine::resources::ResourcesController>()->shader("blinn-phong");
    prep_draw_shader(shader);
    draw_house(shader);
    draw_grass(shader);
    draw_pumpkins(shader);
}

void MainController::draw_house(engine::resources::Shader *shader) {
    shader->set_mat4("model", glm::scale(glm::mat4(30.0f), glm::vec3(1.0f)));

    auto house = get<engine::resources::ResourcesController>()->model("house");
    house->draw(shader);
}

void MainController::draw_grass(engine::resources::Shader *shader) {
    shader->set_mat4("model",
        glm::translate(
        glm::scale(glm::mat4(0.1f),
        glm::vec3(1.0f)),
        glm::vec3(0, -87.f, 0)
        ));

    auto grass = get<engine::resources::ResourcesController>()->model("grass");
    grass->draw_instanced(shader);
}

void MainController::draw_pumpkins(engine::resources::Shader *shader) {
    shader->set_float("exposure", m_pumpkin_exposure);
    shader->set_float("gamma", m_pumpkin_gamma);

    shader->set_bool("invertNormals", true);

    shader->set_int("point_light_count", 5);

    engine::resources::Model *pumpkins[]= {
        get<engine::resources::ResourcesController>()->model("pumpkin1"),
        get<engine::resources::ResourcesController>()->model("pumpkin2"),
        get<engine::resources::ResourcesController>()->model("pumpkin3"),
        get<engine::resources::ResourcesController>()->model("pumpkin4"),
        get<engine::resources::ResourcesController>()->model("pumpkin5"),
    };

    for(int i = 0; i < 5; i++) {
        glm::mat4 pumpkin_pos = glm::mat4(1.f);
        glm::mat4 pumpkin_light;
        pumpkin_pos = glm::translate(pumpkin_pos, glm::vec3(12.f, -8.0f+m_x_offset*200, -1.0f));
        pumpkin_pos = glm::scale(pumpkin_pos, glm::vec3(m_pumpkin_scale));
        pumpkin_pos = glm::rotate(pumpkin_pos, glm::radians(72.0f*(i+1) + m_x_offset*20000), glm::vec3(0.0f, 1.0f, 0.0f));
        pumpkin_pos = glm::translate(pumpkin_pos, glm::vec3(-4.7f+m_x_offset*200, 0.0f, 0.0f));

        shader->set_mat4("model", pumpkin_pos);

        pumpkin_light = glm::translate(pumpkin_pos, glm::vec3(12.f, -8.0f+m_x_offset*200, -1.0f));
        pumpkin_light = glm::rotate(pumpkin_pos, glm::radians(72.0f*(i+1)-9.f + m_x_offset*20000), glm::vec3(0.0f, 1, 0.0f));
        pumpkin_light = glm::translate(pumpkin_pos, glm::vec3(-5.0f+m_x_offset*200, 0.0f, 0.0f));

        shader->set_vec3(std::format("point_light.position[{}]", i),glm::vec4(1.f) * pumpkin_light);
        shader->set_vec3(std::format("point_light[{}].ambient", i), glm::vec3(.2, .2 ,.2));
        shader->set_vec3(std::format("point_light[{}].diffuse", i), glm::vec3(4.9, 4.9 ,4.9)*m_pumpkin_color_intensity);
        shader->set_vec3(std::format("point_light[{}].specular", i), glm::vec3(0.3, 0.3 ,0.));
        shader->set_float(std::format("point_light[{}].constant", i), 1);
        shader->set_float(std::format("point_light[{}].linear", i), 0.09f);
        shader->set_float(std::format("point_light[{}].quadratic", i),  0.0032f);

        pumpkins[i]->draw(shader);
    }

};

// ReSharper disable once CppMemberFunctionMayBeStatic
void MainController::draw_skybox() { // NOLINT(*-convert-member-functions-to-static)
    const auto shader = get<engine::resources::ResourcesController>()->shader("skybox");
    const engine::resources::Skybox *skybox_cube = get<engine::resources::ResourcesController>()->skybox("fancy");
    get<engine::graphics::GraphicsController>()->draw_skybox(shader, skybox_cube);
}

void MainController::window_resize(int width, int height) {
    m_bloom->resize(width, height);
}

}// namespace app
