/*
 * Copyright (c) 2026 Michael Carlie
 *
 * Permission is hereby granted, free
 * of charge, to any person obtaining a copy
 * of this software and associated
 * documentation files (the "Software"), to deal
 * in the Software without
 * restriction, including without limitation the rights
 * to use, copy, modify,
 * merge, publish, distribute, sublicense, and/or sell
 * copies of the
 * Software, and to permit persons to whom the Software is
 * furnished to do
 * so, subject to the following conditions:
 *
 * The above copyright notice and
 * this permission notice shall be included in
 * all copies or substantial
 * portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT
 * WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE
 * WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE
 * LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF
 * CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH
 * THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef INCLUDE_VULKANENGINE_OBJMESH_H_
#define INCLUDE_VULKANENGINE_OBJMESH_H_

#include <VulkanEngine/BoundingBox.h>
#include <VulkanEngine/GraphicsPipeline.h>
#include <VulkanEngine/MeshBase.h>
#include <VulkanEngine/SceneObject.h>
#include <VulkanEngine/UniformBuffer.h>

#include <array>
#include <filesystem>  // NOLINT(build/c++17)
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "GraphicsPipeline.h"

namespace VulkanEngine {

/// A SceneObject which represents an OBJMesh.
class OBJMesh : public SceneObject {
 public:
  /// Constructor.
  /// \param obj_file Path to obj file.
  /// \param mtl_path Path to the associated MTL file.
  OBJMesh(std::filesystem::path obj_file, std::filesystem::path mtl_path = "",
          const std::shared_ptr<Shader> _shader = std::shared_ptr<Shader>());

  /// Destructor.
  virtual ~OBJMesh();

  /// \return The OBJMesh's bounding box.
  const BoundingBox<Eigen::Vector3f>& getBoundingBox() const;

  /// Set the position and enabled state of the camera-following point light.
  void setPointLight(const Eigen::Vector3f& position, bool enabled);

  /// Set local transforms for repeated draws of the loaded mesh.
  void setInstanceTransforms(
      const std::vector<Eigen::Matrix4f>& _instance_transforms);

 private:
  struct MvpUbo {
    Eigen::Matrix4f model;
    Eigen::Matrix4f view;
    Eigen::Matrix4f projection;
    Eigen::Vector4f point_light_position_enabled;
  };

  struct Material {
    std::array<float, 4> ambient = {0.8, 0.8, 0.8, 0.0};
    std::array<float, 4> diffuse = {1.0, 1.0, 1.0, 1.0};
    std::array<float, 4> specular = {1.0, 1.0, 1.0, 0.0};
    float roughness = 1.0f;
    float metallic = 0.0f;
    float clearcoat = 0.0f;
    float padding = 0.0f;
    std::array<float, 4> emissive = {0.0, 0.0, 0.0, 0.0};
  };

  /// \param scene_state Contains information about the current state of the
  /// scene.
  void update(std::shared_ptr<SceneState> scene_state) override;

  /// Load an obj file from the given path
  /// \param obj_path Path to the obj file.
  /// \param mtl_path Optional path to the mtl file.
  void loadOBJ(const char* obj_path, const char* mtl_path);

  /// \return Auto generated vertex shader for this OBJMesh.
  /// \param has_tex_coords Set to true if the obj has texture coordinates.
  const std::string getVertexShaderString() const;

  /// \return Auto generated fragment shader for this OBJMesh.
  /// \param has_texture Set to true if the material has a diffuse texture.
  /// \param has_alpha_texture Set to true if the material has an alpha texture.
  const std::string getFragmentShaderString(bool has_texture,
                                            bool has_alpha_texture,
                                            bool has_roughness_texture,
                                            bool has_metallic_texture,
                                            bool has_normal_texture,
                                            bool has_emissive_texture) const;

  /// Meshes composing this OBJMesh.
  std::vector<std::shared_ptr<MeshBase>> meshes;

  /// The shader to use for rendering the OBJMesh.
  std::vector<std::shared_ptr<Shader>> shaders;

  std::vector<std::shared_ptr<GraphicsPipeline>> graphics_pipelines;

  /// True for meshes whose materials require alpha blending.
  std::vector<bool> transparent_meshes;

  /// Model view projection uniform buffers for each frame in flight.
  std::vector<std::shared_ptr<UniformBuffer<MvpUbo>>> mvp_buffers;

  std::vector<std::vector<std::shared_ptr<UniformBuffer<Material>>>>
      material_buffers;

  /// Textures belonging to this mesh.
  std::unordered_map<std::string, std::shared_ptr<Descriptor>> textures;

  /// Alpha textures belonging to this mesh.
  std::unordered_map<std::string, std::shared_ptr<Descriptor>> alpha_textures;

  /// PBR roughness textures belonging to this mesh.
  std::unordered_map<std::string, std::shared_ptr<Descriptor>>
      roughness_textures;

  /// PBR metallic textures belonging to this mesh.
  std::unordered_map<std::string, std::shared_ptr<Descriptor>>
      metallic_textures;

  /// Normal textures belonging to this mesh.
  std::unordered_map<std::string, std::shared_ptr<Descriptor>> normal_textures;

  /// Emissive textures belonging to this mesh.
  std::unordered_map<std::string, std::shared_ptr<Descriptor>>
      emissive_textures;

  /// True if the graphics pipeline has been updated.
  bool graphics_pipeline_updated;

  Eigen::Vector3f point_light_position;
  bool point_light_enabled;

  /// The OBJMesh's bounding box.
  BoundingBox<Eigen::Vector3f> bounding_box;

  /// Local transforms for the mesh placements sharing its loaded resources.
  std::vector<Eigen::Matrix4f> instance_transforms;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_OBJMESH_H_
