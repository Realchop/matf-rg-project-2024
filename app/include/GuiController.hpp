#ifndef MATF_RG_PROJECT_GUICONTROLLER_HPP
#define MATF_RG_PROJECT_GUICONTROLLER_HPP
#include <engine/core/Engine.hpp>
#include <engine/graphics/GraphicsController.hpp>

namespace app {
class GuiController final : public engine::core::Controller {

public:
    void update_value(std::string name, float value);

private:
    void initialize() override;

    bool loop() override;

    void poll_events() override;

    void update() override;

    void begin_draw() override;

    void draw() override;

    void end_draw() override;

    engine::graphics::GraphicsController *m_graphics{nullptr};

    std::map<std::string, float> m_kvs;
};

}

#endif//MATF_RG_PROJECT_GUICONTROLLER_HPP
