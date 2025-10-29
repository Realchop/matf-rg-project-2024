
#include <engine/resources/Model.hpp>
#include <engine/resources/Shader.hpp>

namespace engine::resources {

void Model::draw(const Shader *shader) {
    shader->use();
    for (auto &mesh: m_meshes) {
        mesh.draw(shader);
    }
}

void Model::destroy() {
    for (auto &mesh: m_meshes) {
        mesh.destroy();
    }
}

void Model::draw_instanced(const Shader* shader) {
    shader->use();
    for (auto &mesh: m_meshes) {
        mesh.draw_instanced(shader);
    }
}

void Model::make_instanced(glm::vec3 offsets[], int count) {
    for (auto &mesh: m_meshes) {
        mesh.make_instanced(offsets, count);
    }
}

}
