#ifndef MATF_RG_PROJECT_BLOOM_HPP
#define MATF_RG_PROJECT_BLOOM_HPP
#include <engine/resources/Shader.hpp>

namespace engine::graphics {
class Bloom {
public:
    Bloom(
        unsigned int width,
        unsigned int height,
        engine::resources::Shader *gaussian_shader,
        engine::resources::Shader *bloom_shader,
        float exposure,
        float gamma);

    void init();
    void resize(unsigned int width, unsigned int height);
    void before_draw();
    void after_draw();
    void terminate();

private:
    float m_exposure;
    float m_gamma;

    unsigned int m_width;
    unsigned int m_height;

    unsigned int m_fbo{0};
    unsigned int m_scene_texture{0};
    unsigned int m_scene_bloomers{0};

    unsigned int m_ping_pong_buffer_1{0};
    unsigned int m_ping_pong_buffer_2{0};
    unsigned int m_ping_pong_texture_1{0};
    unsigned int m_ping_pong_texture_2{0};

    unsigned int m_rbo{0};

    unsigned int m_quad_vbo{0};
    unsigned int m_quad_vao{0};

    resources::Shader *m_gaussian_shader;
    resources::Shader *m_bloom_shader;

    void render_quad();
};

}
#endif//MATF_RG_PROJECT_BLOOM_HPP
