#ifndef MATF_RG_PROJECT_MATERIAL_HPP
#define MATF_RG_PROJECT_MATERIAL_HPP

#include <assimp/material.h>
#include <glm/vec4.hpp>

namespace engine::resources {

class Material {
public:
    explicit Material(const aiMaterial* material);
    ~Material() = default;

    std::string name;
    std::string shader_name;

    int illum;

    static void get_shader_type_from_material_name(std::string& name, std::string& shader_name);

    // phong
    glm::vec4 ambient{};
    glm::vec4 diffuse{};
    glm::vec4 specular{};
    glm::vec4 emissive{};

    float shiny;

    std::optional<std::string> ambient_texture;
    std::optional<std::string> diffuse_texture;
    std::optional<std::string> specular_texture;
    std::optional<std::string> emissive_texture;

    // pbr
    glm::vec4 base_color{};

    float roughness;
    float metalness;

    std::optional<std::string> metalic_texture;
    std::optional<std::string> roughness_texture;
    std::optional<std::string> base_color_texture;
};

}

#endif//MATF_RG_PROJECT_MATERIAL_HPP
