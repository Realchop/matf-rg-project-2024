#include <engine/graphics/Bloom.hpp>
#include <engine/graphics/OpenGL.hpp>
#include <glad/glad.h>

namespace engine::graphics {


Bloom::Bloom(
    unsigned int width,
    unsigned int height,
    engine::resources::Shader *gaussian_shader,
    engine::resources::Shader *bloom_shader,
    float exposure,
    float gamma
    )
: m_width(width),
m_height(height),
m_gaussian_shader(gaussian_shader),
m_bloom_shader(bloom_shader),
m_exposure(exposure),
m_gamma(gamma) {
    init();
}

void Bloom::init() {
    CHECKED_GL_CALL(glGenFramebuffers, 1, &m_fbo);
    CHECKED_GL_CALL(glBindFramebuffer, GL_FRAMEBUFFER, m_fbo);

    CHECKED_GL_CALL(glGenTextures, 1, &m_scene_texture);
    CHECKED_GL_CALL(glBindTexture, GL_TEXTURE_2D, m_scene_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_width, m_height, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_scene_texture, 0);
    CHECKED_GL_CALL(glBindTexture, GL_TEXTURE_2D, 0);

    CHECKED_GL_CALL(glGenTextures, 1, &m_scene_bloomers);
    CHECKED_GL_CALL(glBindTexture, GL_TEXTURE_2D, m_scene_bloomers);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_width, m_height, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, m_scene_bloomers, 0);
    CHECKED_GL_CALL(glBindTexture, GL_TEXTURE_2D, 0);

    glGenRenderbuffers(1, &m_rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, m_rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, m_width, m_height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_rbo);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_scene_texture, 0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glGenFramebuffers(1, &m_ping_pong_buffer_1);
    glGenTextures(1, &m_ping_pong_texture_1);

    glBindFramebuffer(GL_FRAMEBUFFER, m_ping_pong_buffer_1);
    glBindTexture(GL_TEXTURE_2D, m_ping_pong_texture_1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_width, m_height, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ping_pong_texture_1, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glGenFramebuffers(1, &m_ping_pong_buffer_2);
    glGenTextures(1, &m_ping_pong_texture_2);

    glBindFramebuffer(GL_FRAMEBUFFER, m_ping_pong_buffer_2);
    glBindTexture(GL_TEXTURE_2D, m_ping_pong_texture_2);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_width, m_height, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ping_pong_texture_2, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

}

void Bloom::resize(unsigned int width, unsigned int height) {
    m_width = width;
    m_height = height;
    init();
}

void Bloom::before_draw() {
    // Pokupi prikaz u svoj frame buffer
    CHECKED_GL_CALL(glBindFramebuffer, GL_FRAMEBUFFER, m_fbo);
    unsigned int attachments[2] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 };
    CHECKED_GL_CALL(glDrawBuffers, 2, attachments);
    CHECKED_GL_CALL(glClear, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Bloom::after_draw() {
    glDisable(GL_DEPTH_TEST);
    bool horizontal = true;
    bool first = true;
    int passes = 10;
    int resin = 0;

    m_gaussian_shader->use();
    for (int i=0; i<passes; ++i) {
        if (i % 2 == 0) {
            glBindFramebuffer(GL_FRAMEBUFFER, m_ping_pong_buffer_1);
            m_gaussian_shader->set_bool("horizontal", horizontal);
            glBindTexture(GL_TEXTURE_2D, first ? m_scene_bloomers : m_ping_pong_buffer_2);
            render_quad();
            resin = 2;
        }
        else {
            glBindFramebuffer(GL_FRAMEBUFFER, m_ping_pong_buffer_2);
            m_gaussian_shader->set_bool("horizontal", horizontal);
            glBindTexture(GL_TEXTURE_2D, first ? m_scene_bloomers : m_ping_pong_buffer_1);
            render_quad();
            resin = 1;
        }
        horizontal = !horizontal;
        if (first) first = false;
    }

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    m_bloom_shader->use();
    m_bloom_shader->set_float("exposure", m_exposure);
    m_bloom_shader->set_float("gamma", m_gamma);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_scene_texture);
    glActiveTexture(GL_TEXTURE1);
    if (resin == 1)
        glBindTexture(GL_TEXTURE_2D, m_ping_pong_texture_1);
    else
        glBindTexture(GL_TEXTURE_2D, m_ping_pong_texture_2);

    render_quad();
    glEnable(GL_DEPTH_TEST);
}

void Bloom::terminate() {
    if (m_fbo)
        CHECKED_GL_CALL(glDeleteFramebuffers, 1, &m_fbo);

    if (m_scene_texture)
        CHECKED_GL_CALL(glDeleteTextures, 1, &m_scene_texture);

    if (m_scene_bloomers)
        CHECKED_GL_CALL(glDeleteTextures, 1, &m_scene_bloomers);

    if (m_ping_pong_texture_1)
        CHECKED_GL_CALL(glDeleteTextures, 1, &m_ping_pong_texture_1);

    if (m_ping_pong_texture_2)
        CHECKED_GL_CALL(glDeleteTextures, 1, &m_ping_pong_texture_2);

    if (m_ping_pong_buffer_1)
        CHECKED_GL_CALL(glDeleteBuffers, 1, &m_ping_pong_buffer_1);

    if (m_ping_pong_buffer_2)
        CHECKED_GL_CALL(glDeleteBuffers, 1, &m_ping_pong_buffer_2);

    if (m_rbo)
        CHECKED_GL_CALL(glDeleteRenderbuffers, 1, &m_rbo);

    if (m_quad_vao)
        CHECKED_GL_CALL(glDeleteVertexArrays, 1, &m_quad_vao);

    if (m_quad_vbo)
        CHECKED_GL_CALL(glDeleteBuffers, 1, &m_quad_vbo);
}

void Bloom::render_quad() {
    if (m_quad_vao == 0)
    {
        float quadVertices[] = {
            -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
             1.0f,  1.0f, 0.0f, 1.0f, 1.0f,
             1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        };

        glGenVertexArrays(1, &m_quad_vao);
        glGenBuffers(1, &m_quad_vbo);
        glBindVertexArray(m_quad_vao);
        glBindBuffer(GL_ARRAY_BUFFER, m_quad_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    }

    glBindVertexArray(m_quad_vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

}

