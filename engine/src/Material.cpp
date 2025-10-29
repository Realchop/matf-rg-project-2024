#include <assimp/ObjMaterial.h>
#include <engine/resources/Material.hpp>
#include <engine/util/Errors.hpp>


namespace engine::resources {
Material::Material(const aiMaterial *material) {
    name = material->GetName().C_Str();
    get_shader_type_from_material_name(name, shader_name);
    illum = 1;

    // phong
    ambient = glm::vec4(0, 0, 0, 0);
    diffuse = glm::vec4(0, 0, 0, 0);
    specular = glm::vec4(0, 0, 0, 0);
    emissive = glm::vec4(0, 0, 0, 0);
    shiny = 0.0f;

    // pbr
    base_color = glm::vec4(0, 0, 0, 0);
    roughness = 0.5f;
    metalness = 0.0f;

    aiColor4D color;
    float prop;

    if (AI_SUCCESS == material->Get(AI_MATKEY_OBJ_ILLUM, prop)) {
        illum = static_cast<int>(prop);
    }

    // phong
    if (AI_SUCCESS == material->Get(AI_MATKEY_COLOR_AMBIENT, color)) {
        ambient = glm::vec4(color.r, color.g, color.b, color.a);
    }

    if (AI_SUCCESS == material->Get(AI_MATKEY_COLOR_DIFFUSE, color)) {
        diffuse = glm::vec4(color.r, color.g, color.b, color.a);
    }

    if (AI_SUCCESS == material->Get(AI_MATKEY_COLOR_SPECULAR, color)) {
        specular = glm::vec4(color.r, color.g, color.b, color.a);
    }

    if (AI_SUCCESS == material->Get(AI_MATKEY_COLOR_EMISSIVE, color)) {
        emissive = glm::vec4(color.r, color.g, color.b, color.a);
    }

    if (AI_SUCCESS == material->Get(AI_MATKEY_SHININESS, prop)) {
        shiny = prop;
    }

    // PBR

    if (AI_SUCCESS == material->Get(AI_MATKEY_BASE_COLOR, color)) {
        base_color = glm::vec4(color.r, color.g, color.b, color.a);
    }
    if (AI_SUCCESS == material->Get(AI_MATKEY_METALLIC_FACTOR, prop)) {
        metalness = prop;
    }
    if (AI_SUCCESS == material->Get(AI_MATKEY_ROUGHNESS_FACTOR, prop)) {
        roughness = prop;
    }

    aiString tex_name;

    // phong
    if ((material->GetTextureCount(aiTextureType_AMBIENT) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_AMBIENT, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
               ambient_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
                RG_GUARANTEE(false, "The model contained ambient texture information, but texture loading failed." );
        }
    }

    if ((material->GetTextureCount(aiTextureType_DIFFUSE) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_DIFFUSE, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
                diffuse_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
            RG_GUARANTEE(false, "The model contained diffuse texture information, but texture loading failed." );
        }
    }

    if ((material->GetTextureCount(aiTextureType_SPECULAR) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_SPECULAR, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
                specular_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
            RG_GUARANTEE(false, "The model contained specular texture information, but texture loading failed." );
        }
    }

    if ((material->GetTextureCount(aiTextureType_EMISSIVE) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_EMISSIVE, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
                emissive_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
            RG_GUARANTEE(false, "The model contained emissive texture information, but texture loading failed." );
        }
    }

    // pbr
    if ((material->GetTextureCount(aiTextureType_BASE_COLOR) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_BASE_COLOR, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
                base_color_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
            RG_GUARANTEE(false, "The model contained ambient texture information, but texture loading failed." );
        }
    }

    if ((material->GetTextureCount(aiTextureType_METALNESS) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_METALNESS, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
                metalic_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
            RG_GUARANTEE(false, "The model contained ambient texture information, but texture loading failed." );
        }
    }

    if ((material->GetTextureCount(aiTextureType_DIFFUSE_ROUGHNESS) > 0)) {
        if (AI_SUCCESS == material->GetTexture(aiTextureType_METALNESS, 0, &tex_name)) {
            if (tex_name.data[0] != '*') {
                roughness_texture = tex_name.C_Str();
            } else {
                RG_GUARANTEE(false, "Material texture doesn't have set name.");
            }
        } else {
            RG_GUARANTEE(false, "The model contained ambient texture information, but texture loading failed." );
        }
    }

}

void Material::get_shader_type_from_material_name(std::string& name, std::string& shader_name) {
    std::string lowercase = name;
    std::ranges::transform(lowercase, lowercase.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    if (lowercase.contains("glass")) {
        shader_name = std::string("glass");
    }
    else if (lowercase.contains("metal")) {
        shader_name = std::string("metal");
    }
    else {
        shader_name = std::string("phong");
    }
}

}// namespace engine::resources
