// Copyright (c) 2026 Michael Carlie
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <VulkanEngine/Mesh.h>
#include <VulkanEngine/MeshBase.h>
#include <VulkanEngine/OBJMesh.h>
#include <VulkanEngine/Scene.h>
#include <VulkanEngine/ShaderImage.h>
#include <VulkanEngine/SingleUsageCommandBuffer.h>
#include <VulkanEngine/Utilities.h>
#include <VulkanEngine/VulkanManager.h>

#include <algorithm>
#include <chrono>
#include <functional>
#include <future>
#include <iostream>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#define STB_IMAGE_IMPLEMENTATION
// PNG channel validation bounds this loop, but GCC cannot prove the bound.
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#endif
#include <stb_image.h>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif

namespace OBJMeshInternal {

template <typename IndexType>
void getShape(const tinyobj::shape_t& shape, const tinyobj::attrib_t& attrib,
              std::vector<std::shared_ptr<VulkanEngine::MeshBase>>& meshes,
              const size_t index) {
  using Vertex = std::tuple<const Eigen::Vector3f&, const Eigen::Vector3f&,
                            const Eigen::Vector2f&>;
  std::unordered_map<Vertex, size_t> unique_vertices;

  const auto default_normal = Eigen::Vector3f(0.0f, 0.0f, 0.0f);
  const auto default_texcoord = Eigen::Vector2f(0.0f, 0.0f);

  std::vector<Eigen::Vector3f> positions;
  positions.reserve(shape.mesh.indices.size());

  std::vector<IndexType> indices;
  indices.reserve(shape.mesh.indices.size());

  std::vector<Eigen::Vector3f> normals;
  normals.reserve(shape.mesh.indices.size());

  std::vector<Eigen::Vector2f> texcoords;
  texcoords.reserve(shape.mesh.indices.size());

  Eigen::Vector3f max_position = {std::numeric_limits<float>::min(),
                                  std::numeric_limits<float>::min(),
                                  std::numeric_limits<float>::min()},
                  min_position = {std::numeric_limits<float>::max(),
                                  std::numeric_limits<float>::max(),
                                  std::numeric_limits<float>::max()};

  bool has_normals = false;
  for (size_t i = 0; i < shape.mesh.indices.size(); ++i) {
    positions.emplace_back(
        attrib.vertices[3 * shape.mesh.indices[i].vertex_index + 0],
        attrib.vertices[3 * shape.mesh.indices[i].vertex_index + 1],
        attrib.vertices[3 * shape.mesh.indices[i].vertex_index + 2]);

    // Calculate bounding box.
    auto& position = positions.back();
    if (position.x() > max_position.x()) {
      max_position.x() = position.x();
    }
    if (position.y() > max_position.y()) {
      max_position.y() = position.y();
    }
    if (position.z() > max_position.z()) {
      max_position.z() = position.z();
    }

    if (position.x() < min_position.x()) {
      min_position.x() = position.x();
    }
    if (position.y() < min_position.y()) {
      min_position.y() = position.y();
    }
    if (position.z() < min_position.z()) {
      min_position.z() = position.z();
    }

    if (shape.mesh.indices[i].normal_index > -1) {
      has_normals = true;
      normals.emplace_back(
          attrib.normals[3 * shape.mesh.indices[i].normal_index + 0],
          attrib.normals[3 * shape.mesh.indices[i].normal_index + 1],
          attrib.normals[3 * shape.mesh.indices[i].normal_index + 2]);
    }

    if (shape.mesh.indices[i].texcoord_index > -1) {
      texcoords.emplace_back(
          attrib.texcoords[2 * shape.mesh.indices[i].texcoord_index + 0],
          1.0f -
              attrib.texcoords[2 * shape.mesh.indices[i].texcoord_index + 1]);
    } else {
      texcoords.emplace_back(Eigen::Vector2f{0.0f, 0.0f});
    }

    Vertex vertex = std::forward_as_tuple(
        positions.back(), normals.empty() ? default_normal : normals.back(),
        texcoords.empty() ? default_texcoord : texcoords.back());

    const auto existing_vertex = unique_vertices.find(vertex);
    if (existing_vertex == unique_vertices.end()) {
      unique_vertices.emplace(vertex, positions.size() - 1);
      indices.push_back(static_cast<IndexType>(positions.size() - 1));
    } else {
      positions.pop_back();
      if (!normals.empty()) {
        normals.pop_back();
      }
      if (!texcoords.empty()) {
        texcoords.pop_back();
      }
      indices.push_back(static_cast<IndexType>(existing_vertex->second));
    }
  }

  if (!has_normals) {
    normals = std::vector<Eigen::Vector3f>(positions.size(),
                                           Eigen::Vector3f(0.0f, 0.0f, 0.0f));
    for (size_t i = 0; i < indices.size(); i += 3) {
      IndexType index0 = indices[i];
      IndexType index1 = indices[i + 1];
      IndexType index2 = indices[i + 2];

      const Eigen::Vector3f& v0 = positions[index0];
      const Eigen::Vector3f& v1 = positions[index1];
      const Eigen::Vector3f& v2 = positions[index2];

      Eigen::Vector3f edge1 = v1 - v0;
      Eigen::Vector3f edge2 = v2 - v0;

      Eigen::Vector3f face_normal = edge1.cross(edge2).normalized();

      normals[index0] += face_normal;
      normals[index1] += face_normal;
      normals[index2] += face_normal;
    }

    // Normalize all vertex normals
    for (auto& normal : normals) {
      normal.normalize();
    }
    has_normals = true;
  }

  using MeshType = VulkanEngine::Mesh<Eigen::Vector3f, IndexType,
                                      Eigen::Vector3f, Eigen::Vector2f>;

  std::shared_ptr<VulkanEngine::VertexAttribute<Eigen::Vector3f>>
      position_attribute(new VulkanEngine::VertexAttribute<Eigen::Vector3f>(
          positions.data(), positions.size(), 0, vk::Format::eR32G32B32Sfloat));

  std::shared_ptr<VulkanEngine::IndexAttribute<IndexType>> index_attribute(
      new VulkanEngine::IndexAttribute<IndexType>(indices.data(),
                                                  indices.size()));

  typename MeshType::template AttributeContainer<Eigen::Vector3f>
      normal_attribute;
  if (!normals.empty()) {
    normal_attribute.emplace_back(
        new VulkanEngine::VertexAttribute<Eigen::Vector3f>(
            normals.data(), normals.size(), 1, vk::Format::eR32G32B32Sfloat));
  }

  typename MeshType::template AttributeContainer<Eigen::Vector2f>
      texcoord_attribute;
  if (!texcoords.empty()) {
    texcoord_attribute.emplace_back(
        new VulkanEngine::VertexAttribute<Eigen::Vector2f>(
            texcoords.data(), texcoords.size(), 2, vk::Format::eR32G32Sfloat));
  }

  // AttributeContainer for additional attributes (normals and texcoords)
  std::tuple<typename MeshType::template AttributeContainer<Eigen::Vector3f>,
             typename MeshType::template AttributeContainer<Eigen::Vector2f>>
      additional_attributes(normal_attribute, texcoord_attribute);

  auto mesh = std::make_shared<MeshType>();
  mesh->setPositions(position_attribute);
  mesh->setIndices(index_attribute);
  mesh->setAttributes(additional_attributes);
  mesh->setBoundingBox(max_position, min_position);
  meshes[index] = mesh;
}

}  // namespace OBJMeshInternal

VulkanEngine::OBJMesh::OBJMesh(
    std::filesystem::path obj_file, std::filesystem::path mtl_path,
    const std::shared_ptr<Shader>
        _shader)  // TODO(michael) support custom shader.
    : SceneObject(),
      graphics_pipeline_updated(false),
      point_light_position(Eigen::Vector3f::Zero()),
      point_light_enabled(false),
      bounding_box(),
      instance_transforms(1, Eigen::Matrix4f::Identity()) {
  std::error_code obj_file_error;
  if (!std::filesystem::exists(obj_file, obj_file_error)) {
    std::cerr << "Provided obj path " + (obj_file.string()) +
                     " is invalid. Error code: "
              << obj_file_error.value() << " " << obj_file_error.message()
              << std::endl;
    return;
  }

  std::error_code mtl_path_error;
  if (!mtl_path.empty()) {
    if (!std::filesystem::exists(mtl_path, mtl_path_error)) {
      std::cerr << "Provided mtl path " + mtl_path.string() +
                       " is invalid. Error code: "
                << mtl_path_error.value() << " " << mtl_path_error.message()
                << std::endl;
    }
    mtl_path = mtl_path.parent_path();
    if (mtl_path.empty()) {
      mtl_path = ".";
    }
    mtl_path /= "";  // tinyobj expects a trailing separator in its base path.
  } else {
    auto obj_file_copy = obj_file;
    mtl_path = obj_file_copy.remove_filename();
  }

  // Load mesh
  loadOBJ(obj_file.string().c_str(), mtl_path.string().c_str());

  // Transfer mesh vertex data to GPU
  VulkanEngine::SingleUsageCommandBuffer command_buffer;
  command_buffer.beginSingleUsageCommandBuffer();
  for (const auto& m : meshes) {
    m->transferBuffers(command_buffer.single_use_command_buffer);
  }
  command_buffer.endSingleUsageCommandBuffer();
}

VulkanEngine::OBJMesh::~OBJMesh() {}

const BoundingBox<Eigen::Vector3f>& VulkanEngine::OBJMesh::getBoundingBox()
    const {
  return bounding_box;
}

void VulkanEngine::OBJMesh::setPointLight(const Eigen::Vector3f& position,
                                          bool enabled) {
  point_light_position = position;
  point_light_enabled = enabled;
}

void VulkanEngine::OBJMesh::setInstanceTransforms(
    const std::vector<Eigen::Matrix4f>& _instance_transforms) {
  if (_instance_transforms.empty()) {
    throw std::invalid_argument("OBJMesh requires at least one instance.");
  }
  instance_transforms = _instance_transforms;
}

void VulkanEngine::OBJMesh::update(std::shared_ptr<SceneState> scene_state) {
  MvpUbo ubo_data;
  ubo_data.projection = scene_state->getProjectionMatrix();
  ubo_data.view = scene_state->getViewMatrix();
  ubo_data.model = scene_state->getTotalTransform();
  ubo_data.point_light_position_enabled.head<3>() = point_light_position;
  ubo_data.point_light_position_enabled.w() = point_light_enabled ? 1.0f : 0.0f;

  for (auto& ub : mvp_buffers) {
    ub->updateBuffer(&ubo_data, sizeof(ubo_data));
  }

  auto& vulkan_manager = VulkanManager::getInstance();

  const auto window = scene_state->getScene().getActiveWindow();
  if (graphics_pipeline_updated) {
    graphics_pipeline_updated = !window->sizeHasChanged();
  }

  if (!graphics_pipeline_updated) {
    graphics_pipelines.clear();
    for (size_t i = 0; i < meshes.size(); ++i) {
      int32_t width = window->getFramebufferWidth();
      int32_t height = window->getFramebufferHeight();
      graphics_pipelines.push_back(
          std::shared_ptr<GraphicsPipeline>(new GraphicsPipeline()));
      graphics_pipelines.back()->setViewPort(0, 0, static_cast<float>(width),
                                             static_cast<float>(height), 0.0f,
                                             1.0f);
      graphics_pipelines.back()->setScissor(0, 0, width, height);
      graphics_pipelines.back()->createGraphicsPipeline(meshes[i], shaders[i],
                                                        !transparent_meshes[i]);
    }
  }
  if (window.get() != nullptr) {
    struct TransparentDraw {
      float view_depth;
      size_t mesh_index;
      size_t instance_index;
    };
    std::vector<TransparentDraw> transparent_draws;

    const auto current_command_buffer =
        vulkan_manager.getCurrentCommandBuffer();
    const uint32_t frame_index =
        static_cast<uint32_t>(vulkan_manager.getCurrentFrame());
    const auto draw_mesh = [&](size_t mesh_index, size_t instance_index) {
      graphics_pipelines[mesh_index]->bindPipeline();
      meshes[mesh_index]->bindVertexBuffers(current_command_buffer);
      meshes[mesh_index]->bindIndexBuffer(current_command_buffer);
      shaders[mesh_index]->bindDescriptorSet(current_command_buffer,
                                             frame_index);
      const Eigen::Matrix4f model =
          ubo_data.model * instance_transforms[instance_index];
      current_command_buffer.pushConstants(
          shaders[mesh_index]->createVkPipelineLayout(),
          vk::ShaderStageFlagBits::eVertex, 0,
          static_cast<uint32_t>(sizeof(Eigen::Matrix4f)), model.data());
      meshes[mesh_index]->draw(current_command_buffer);
    };

    for (size_t instance_index = 0; instance_index < instance_transforms.size();
         ++instance_index) {
      const Eigen::Matrix4f model =
          ubo_data.model * instance_transforms[instance_index];
      for (size_t mesh_index = 0; mesh_index < meshes.size(); ++mesh_index) {
        if (!transparent_meshes[mesh_index]) {
          draw_mesh(mesh_index, instance_index);
          continue;
        }

        const auto& mesh_bounds =
            meshes[mesh_index]->getBoundingBox<Eigen::Vector3f>();
        const Eigen::Vector3f center =
            (mesh_bounds.max + mesh_bounds.min) * 0.5f;
        const Eigen::Vector4f view_position =
            ubo_data.view * model *
            Eigen::Vector4f(center.x(), center.y(), center.z(), 1.0f);
        transparent_draws.push_back(
            {view_position.z(), mesh_index, instance_index});
      }
    }

    std::stable_sort(transparent_draws.begin(), transparent_draws.end(),
                     [](const auto& lhs, const auto& rhs) {
                       return lhs.view_depth < rhs.view_depth;
                     });
    for (const auto& transparent_draw : transparent_draws) {
      draw_mesh(transparent_draw.mesh_index, transparent_draw.instance_index);
    }
  }

  graphics_pipeline_updated = true;

  SceneObject::update(scene_state);
}

void processShapeChunk(
    size_t start, size_t end, const std::vector<tinyobj::shape_t>& shapes,
    const tinyobj::attrib_t& attrib,
    std::vector<std::shared_ptr<VulkanEngine::MeshBase>>& meshes,
    std::mutex& log_shapes_processsing, size_t& processed_shapes) {
  for (size_t i = start; i < end; ++i) {
    if (shapes[i].mesh.indices.size() > std::numeric_limits<uint16_t>::max()) {
      OBJMeshInternal::getShape<uint32_t>(shapes[i], attrib, meshes, i);
    } else {
      OBJMeshInternal::getShape<uint16_t>(shapes[i], attrib, meshes, i);
    }
  }
  std::lock_guard<std::mutex> lock(log_shapes_processsing);
  processed_shapes += end - start;
  std::cout << "\rProcessing shapes: " << processed_shapes << "/"
            << shapes.size() << std::flush;
}

void computeBoundingBox(
    const std::vector<std::shared_ptr<VulkanEngine::MeshBase>>& meshes,
    BoundingBox<Eigen::Vector3f>& bounding_box) {
  for (const auto& mesh : meshes) {
    // Calculate the bbox for the whole OBJ
    const auto& mesh_bbox = mesh->getBoundingBox<Eigen::Vector3f>();
    if (mesh_bbox.max.x() > bounding_box.max.x()) {
      bounding_box.max.x() = mesh_bbox.max.x();
    }
    if (mesh_bbox.max.y() > bounding_box.max.y()) {
      bounding_box.max.y() = mesh_bbox.max.y();
    }
    if (mesh_bbox.max.z() > bounding_box.max.z()) {
      bounding_box.max.z() = mesh_bbox.max.z();
    }

    if (mesh_bbox.min.x() < bounding_box.min.x()) {
      bounding_box.min.x() = mesh_bbox.min.x();
    }
    if (mesh_bbox.min.y() < bounding_box.min.y()) {
      bounding_box.min.y() = mesh_bbox.min.y();
    }
    if (mesh_bbox.min.z() < bounding_box.min.z()) {
      bounding_box.min.z() = mesh_bbox.min.z();
    }
  }
}

void VulkanEngine::OBJMesh::loadOBJ(const char* obj_path,
                                    const char* mtl_path) {
  auto begin = std::chrono::system_clock::now();

  tinyobj::attrib_t attrib;
  std::vector<tinyobj::shape_t> shapes;
  std::vector<tinyobj::material_t> materials;
  std::string err;

  // TODO(michael) Get rid of need to triangulate using primitive restart
  if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &err, obj_path, mtl_path,
                        true)) {
    throw std::runtime_error(
        "Could not load obj file: " + std::string(obj_path) + ", " + err);
  }

  auto time = std::chrono::duration_cast<std::chrono::milliseconds>(
                  std::chrono::system_clock::now() - begin)
                  .count();
  std::cout << "Load obj time: " << time << "(ms)" << std::endl;

  bounding_box.max = {std::numeric_limits<float>::min(),
                      std::numeric_limits<float>::min(),
                      std::numeric_limits<float>::min()};
  bounding_box.min = {std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max(),
                      std::numeric_limits<float>::max()};

  mvp_buffers.resize(VulkanManager::getInstance().getFramesInFlight());
  for (auto& ub : mvp_buffers) {
    ub.reset(new VulkanEngine::UniformBuffer<MvpUbo>(0));
  }

  material_buffers.resize(VulkanManager::getInstance().getFramesInFlight());

  meshes.resize(shapes.size());

  std::vector<std::string> diffuse_texture_names;
  std::vector<std::string> alpha_texture_names;
  std::vector<std::string> roughness_texture_names;
  std::vector<std::string> metallic_texture_names;
  std::vector<std::string> normal_texture_names;
  std::vector<std::string> emissive_texture_names;
  std::unordered_set<std::string> unique_diffuse_texture_names;
  std::unordered_set<std::string> unique_alpha_texture_names;
  std::unordered_set<std::string> unique_roughness_texture_names;
  std::unordered_set<std::string> unique_metallic_texture_names;
  std::unordered_set<std::string> unique_normal_texture_names;
  std::unordered_set<std::string> unique_emissive_texture_names;
  for (const auto& shape : shapes) {
    if (shape.mesh.material_ids.empty()) {
      continue;
    }

    const int material_id = shape.mesh.material_ids[0];
    if (material_id < 0 ||
        static_cast<size_t>(material_id) >= materials.size()) {
      continue;
    }

    const auto& material = materials[material_id];
    if (!material.diffuse_texname.empty() &&
        unique_diffuse_texture_names.insert(material.diffuse_texname).second) {
      diffuse_texture_names.push_back(material.diffuse_texname);
    }
    if (!material.alpha_texname.empty() &&
        unique_alpha_texture_names.insert(material.alpha_texname).second) {
      alpha_texture_names.push_back(material.alpha_texname);
    }
    if (!material.roughness_texname.empty() &&
        unique_roughness_texture_names.insert(material.roughness_texname)
            .second) {
      roughness_texture_names.push_back(material.roughness_texname);
    }
    if (!material.metallic_texname.empty() &&
        unique_metallic_texture_names.insert(material.metallic_texname)
            .second) {
      metallic_texture_names.push_back(material.metallic_texname);
    }
    const std::string& normal_texture_name = material.normal_texname.empty()
                                                 ? material.bump_texname
                                                 : material.normal_texname;
    if (!normal_texture_name.empty() &&
        unique_normal_texture_names.insert(normal_texture_name).second) {
      normal_texture_names.push_back(normal_texture_name);
    }
    if (!material.emissive_texname.empty() &&
        unique_emissive_texture_names.insert(material.emissive_texname)
            .second) {
      emissive_texture_names.push_back(material.emissive_texname);
    }
  }

  struct TextureRequest {
    std::string name;
    enum class Kind { Base, Alpha, Roughness, Metallic, Normal, Emissive };
    Kind kind;
  };
  std::vector<TextureRequest> texture_requests;
  for (const auto& texture_name : diffuse_texture_names) {
    texture_requests.push_back({texture_name, TextureRequest::Kind::Base});
  }
  for (const auto& texture_name : alpha_texture_names) {
    texture_requests.push_back({texture_name, TextureRequest::Kind::Alpha});
  }
  for (const auto& texture_name : roughness_texture_names) {
    texture_requests.push_back({texture_name, TextureRequest::Kind::Roughness});
  }
  for (const auto& texture_name : metallic_texture_names) {
    texture_requests.push_back({texture_name, TextureRequest::Kind::Metallic});
  }
  for (const auto& texture_name : normal_texture_names) {
    texture_requests.push_back({texture_name, TextureRequest::Kind::Normal});
  }
  for (const auto& texture_name : emissive_texture_names) {
    texture_requests.push_back({texture_name, TextureRequest::Kind::Emissive});
  }

  const size_t num_threads = std::min(
      meshes.size(),
      static_cast<size_t>(std::max(1u, std::thread::hardware_concurrency())));
  std::vector<std::future<void>> futures;

  std::mutex log_shapes_processing;
  size_t processed_shapes = 0;

  for (size_t i = 0; i < num_threads; ++i) {
    const size_t start = i * meshes.size() / num_threads;
    const size_t end = (i + 1) * meshes.size() / num_threads;

    futures.push_back(std::async(
        std::launch::async, processShapeChunk, start, end, std::ref(shapes),
        std::ref(attrib), std::ref(meshes), std::ref(log_shapes_processing),
        std::ref(processed_shapes)));
  }

  // Wait for all threads to finish
  for (auto& f : futures) {
    f.get();
  }
  std::cout << std::endl;

  struct DecodedTexture {
    std::string name;
    enum class Kind { Base, Alpha, Roughness, Metallic, Normal, Emissive };
    Kind kind = Kind::Base;
    int width = 0;
    int height = 0;
    std::vector<unsigned char> pixels;
  };

  std::vector<DecodedTexture> decoded_textures(texture_requests.size());
  if (!texture_requests.empty()) {
    const size_t texture_thread_count = std::min(
        texture_requests.size(),
        static_cast<size_t>(std::max(1u, std::thread::hardware_concurrency())));
    const size_t texture_chunk_size =
        (texture_requests.size() + texture_thread_count - 1) /
        texture_thread_count;
    std::vector<std::future<void>> texture_futures;

    for (size_t thread_index = 0; thread_index < texture_thread_count;
         ++thread_index) {
      const size_t start = thread_index * texture_chunk_size;
      const size_t end =
          std::min(start + texture_chunk_size, texture_requests.size());
      texture_futures.push_back(std::async(std::launch::async, [&, start, end] {
        for (size_t i = start; i < end; ++i) {
          auto& decoded = decoded_textures[i];
          decoded.name = texture_requests[i].name;
          switch (texture_requests[i].kind) {
            case TextureRequest::Kind::Base:
              decoded.kind = DecodedTexture::Kind::Base;
              break;
            case TextureRequest::Kind::Alpha:
              decoded.kind = DecodedTexture::Kind::Alpha;
              break;
            case TextureRequest::Kind::Roughness:
              decoded.kind = DecodedTexture::Kind::Roughness;
              break;
            case TextureRequest::Kind::Metallic:
              decoded.kind = DecodedTexture::Kind::Metallic;
              break;
            case TextureRequest::Kind::Normal:
              decoded.kind = DecodedTexture::Kind::Normal;
              break;
            case TextureRequest::Kind::Emissive:
              decoded.kind = DecodedTexture::Kind::Emissive;
              break;
          }

          const std::string texture_path = std::string(mtl_path) + decoded.name;
          std::unique_ptr<unsigned char, decltype(&stbi_image_free)> image_data(
              stbi_load(texture_path.c_str(), &decoded.width, &decoded.height,
                        nullptr, 4),
              &stbi_image_free);
          if (!image_data) {
            continue;
          }

          const size_t image_size =
              static_cast<size_t>(decoded.width) * decoded.height * 4;
          decoded.pixels.assign(image_data.get(),
                                image_data.get() + image_size);
        }
      }));
    }

    for (auto& future : texture_futures) {
      future.get();
    }
  }

  std::thread compute_bbox_thread(computeBoundingBox, std::ref(meshes),
                                  std::ref(bounding_box));

  using RGBATexture2D1S = VulkanEngine::StagedBuffer<VulkanEngine::ShaderImage<
      vk::Format::eR8G8B8A8Unorm, vk::ImageType::e2D, vk::ImageTiling::eOptimal,
      vk::SampleCountFlagBits::e1>>;

  VulkanEngine::SingleUsageCommandBuffer texture_command_buffer;
  bool texture_command_buffer_started = false;
  std::unordered_set<std::string> diffuse_alpha_texture_names;
  for (const auto& decoded : decoded_textures) {
    if (decoded.pixels.empty()) {
      std::cerr << "OBJMesh texture: " << decoded.name << " could not be loaded"
                << std::endl;
      continue;
    }

    if (decoded.kind == DecodedTexture::Kind::Base) {
      for (size_t alpha_index = 3; alpha_index < decoded.pixels.size();
           alpha_index += 4) {
        if (decoded.pixels[alpha_index] < 255) {
          diffuse_alpha_texture_names.insert(decoded.name);
          break;
        }
      }
    }

    uint32_t binding = 1;
    switch (decoded.kind) {
      case DecodedTexture::Kind::Base:
      case DecodedTexture::Kind::Alpha:
        binding = decoded.kind == DecodedTexture::Kind::Base ? 1 : 2;
        break;
      case DecodedTexture::Kind::Roughness:
        binding = 4;
        break;
      case DecodedTexture::Kind::Metallic:
        binding = 5;
        break;
      case DecodedTexture::Kind::Normal:
        binding = 6;
        break;
      case DecodedTexture::Kind::Emissive:
        binding = 7;
        break;
    }

    if (!texture_command_buffer_started) {
      texture_command_buffer.beginSingleUsageCommandBuffer();
      texture_command_buffer_started = true;
    }

    auto texture = std::make_shared<RGBATexture2D1S>(
        vk::ImageLayout::eUndefined,
        vk::ImageUsageFlagBits::eTransferDst |
            vk::ImageUsageFlagBits::eTransferSrc |
            vk::ImageUsageFlagBits::eSampled,
        VMA_MEMORY_USAGE_GPU_ONLY, static_cast<uint32_t>(decoded.width),
        static_cast<uint32_t>(decoded.height), 1, sizeof(unsigned char) * 4,
        binding, 1, vk::DescriptorType::eCombinedImageSampler,
        vk::ShaderStageFlagBits::eFragment);
    texture->setImageData(decoded.pixels.data());
    texture->createImageView(vk::ImageViewType::e2D,
                             vk::ImageAspectFlagBits::eColor);
    texture->createSampler();
    texture->transferBuffer(texture_command_buffer.single_use_command_buffer);
    switch (decoded.kind) {
      case DecodedTexture::Kind::Base:
        textures[decoded.name] = texture;
        break;
      case DecodedTexture::Kind::Alpha:
        alpha_textures[decoded.name] = texture;
        break;
      case DecodedTexture::Kind::Roughness:
        roughness_textures[decoded.name] = texture;
        break;
      case DecodedTexture::Kind::Metallic:
        metallic_textures[decoded.name] = texture;
        break;
      case DecodedTexture::Kind::Normal:
        normal_textures[decoded.name] = texture;
        break;
      case DecodedTexture::Kind::Emissive:
        emissive_textures[decoded.name] = texture;
        break;
    }
    std::cout << "Loaded texture: " << decoded.name << std::endl;
  }
  if (texture_command_buffer_started) {
    texture_command_buffer.endSingleUsageCommandBuffer();
  }

  std::cout << "Processing materials..." << std::endl;

  transparent_meshes.resize(shapes.size(), false);
  for (auto i = 0; i < shapes.size(); ++i) {
    int material_id =
        shapes[i]
            .mesh.material_ids[0];  // TODO(michael) support per face materials.
    if (material_id == -1) {
      for (auto& material_buffer_list : material_buffers) {
        auto material_buffer = std::shared_ptr<UniformBuffer<Material>>(
            new VulkanEngine::UniformBuffer<Material>(3));
        Material material_data;
        material_buffer->updateBuffer(&material_data, sizeof(material_data));
        material_buffer_list.push_back(material_buffer);
      }
    } else {
      const auto& source_material = materials[material_id];
      const bool uses_transparency_illumination =
          source_material.illum >= 4 && source_material.diffuse[0] == 0.0f &&
          source_material.diffuse[1] == 0.0f &&
          source_material.diffuse[2] == 0.0f;
      transparent_meshes[i] = source_material.dissolve < 1.0f ||
                              !source_material.alpha_texname.empty() ||
                              uses_transparency_illumination ||
                              diffuse_alpha_texture_names.count(
                                  source_material.diffuse_texname) > 0;
      for (auto& material_buffer_list : material_buffers) {
        auto material_buffer = std::shared_ptr<UniformBuffer<Material>>(
            new VulkanEngine::UniformBuffer<Material>(3));
        Material material_data;
        material_data.ambient[0] = materials[material_id].ambient[0];
        material_data.ambient[1] = materials[material_id].ambient[1];
        material_data.ambient[2] = materials[material_id].ambient[2];
        material_data.diffuse[0] = materials[material_id].diffuse[0];
        material_data.diffuse[1] = materials[material_id].diffuse[1];
        material_data.diffuse[2] = materials[material_id].diffuse[2];
        material_data.diffuse[3] = materials[material_id].dissolve;
        if (uses_transparency_illumination) {
          for (size_t color_channel = 0; color_channel < 3; ++color_channel) {
            material_data.ambient[color_channel] =
                std::max(material_data.ambient[color_channel],
                         materials[material_id].specular[color_channel]);
          }
          // Approximate material transmission; refraction is not implemented.
          material_data.diffuse[3] *= 0.2f;
        }
        if ((!materials[material_id].diffuse_texname.empty() ||
             !materials[material_id].alpha_texname.empty()) &&
            material_data.diffuse[0] == 0.0f &&
            material_data.diffuse[1] == 0.0f &&
            material_data.diffuse[2] == 0.0f) {
          material_data.diffuse[0] = 1.0f;
          material_data.diffuse[1] = 1.0f;
          material_data.diffuse[2] = 1.0f;
        }
        material_data.specular[0] = materials[material_id].specular[0];
        material_data.specular[1] = materials[material_id].specular[1];
        material_data.specular[2] = materials[material_id].specular[2];
        material_data.roughness =
            std::clamp(source_material.roughness, 0.0f, 1.0f);
        material_data.metallic =
            std::clamp(source_material.metallic, 0.0f, 1.0f);
        material_data.clearcoat =
            std::clamp(source_material.clearcoat_thickness, 0.0f, 1.0f);
        material_data.emissive[0] = source_material.emission[0];
        material_data.emissive[1] = source_material.emission[1];
        material_data.emissive[2] = source_material.emission[2];
        material_data.emissive[3] = 1.0f;
        material_buffer->updateBuffer(&material_data, sizeof(material_data));
        material_buffer_list.push_back(material_buffer);
      }
    }

    std::shared_ptr<RGBATexture2D1S> texture;
    std::shared_ptr<RGBATexture2D1S> alpha_texture;
    std::shared_ptr<RGBATexture2D1S> roughness_texture;
    std::shared_ptr<RGBATexture2D1S> metallic_texture;
    std::shared_ptr<RGBATexture2D1S> normal_texture;
    std::shared_ptr<RGBATexture2D1S> emissive_texture;

    if (material_id != -1) {
      const auto texture_it =
          textures.find(materials[material_id].diffuse_texname);
      if (texture_it != textures.end()) {
        texture = std::static_pointer_cast<RGBATexture2D1S>(texture_it->second);
      }
      const auto alpha_texture_it =
          alpha_textures.find(materials[material_id].alpha_texname);
      if (alpha_texture_it != alpha_textures.end()) {
        alpha_texture =
            std::static_pointer_cast<RGBATexture2D1S>(alpha_texture_it->second);
      }
      const auto roughness_texture_it =
          roughness_textures.find(materials[material_id].roughness_texname);
      if (roughness_texture_it != roughness_textures.end()) {
        roughness_texture = std::static_pointer_cast<RGBATexture2D1S>(
            roughness_texture_it->second);
      }
      const auto metallic_texture_it =
          metallic_textures.find(materials[material_id].metallic_texname);
      if (metallic_texture_it != metallic_textures.end()) {
        metallic_texture = std::static_pointer_cast<RGBATexture2D1S>(
            metallic_texture_it->second);
      }
      const std::string& normal_texture_name =
          materials[material_id].normal_texname.empty()
              ? materials[material_id].bump_texname
              : materials[material_id].normal_texname;
      const auto normal_texture_it = normal_textures.find(normal_texture_name);
      if (normal_texture_it != normal_textures.end()) {
        normal_texture = std::static_pointer_cast<RGBATexture2D1S>(
            normal_texture_it->second);
      }
      const auto emissive_texture_it =
          emissive_textures.find(materials[material_id].emissive_texname);
      if (emissive_texture_it != emissive_textures.end()) {
        emissive_texture = std::static_pointer_cast<RGBATexture2D1S>(
            emissive_texture_it->second);
      }
    }

    std::shared_ptr<Shader> shader;
    std::shared_ptr<ShaderModule> vertex_shader(new ShaderModule(
        getVertexShaderString(), false, vk::ShaderStageFlagBits::eVertex));
    std::shared_ptr<ShaderModule> fragment_shader(new ShaderModule(
        getFragmentShaderString(
            texture.get() != nullptr, alpha_texture.get() != nullptr,
            roughness_texture.get() != nullptr,
            metallic_texture.get() != nullptr, normal_texture.get() != nullptr,
            emissive_texture.get() != nullptr),
        false, vk::ShaderStageFlagBits::eFragment));
    shader.reset(new Shader({fragment_shader, vertex_shader}));
    shader->setPushConstantRanges({vk::PushConstantRange(
        vk::ShaderStageFlagBits::eVertex, 0,
        static_cast<uint32_t>(sizeof(Eigen::Matrix4f)))});

    std::vector<std::vector<std::shared_ptr<Descriptor>>> descriptors;
    for (size_t j = 0; j < VulkanManager::getInstance().getFramesInFlight();
         ++j) {
      std::vector<std::shared_ptr<Descriptor>> frame_descriptors;
      if (texture.get() != nullptr) {
        frame_descriptors.push_back(texture);
      }
      if (alpha_texture.get() != nullptr) {
        frame_descriptors.push_back(alpha_texture);
      }
      if (roughness_texture.get() != nullptr) {
        frame_descriptors.push_back(roughness_texture);
      }
      if (metallic_texture.get() != nullptr) {
        frame_descriptors.push_back(metallic_texture);
      }
      if (normal_texture.get() != nullptr) {
        frame_descriptors.push_back(normal_texture);
      }
      if (emissive_texture.get() != nullptr) {
        frame_descriptors.push_back(emissive_texture);
      }
      frame_descriptors.push_back(mvp_buffers[j]);
      frame_descriptors.push_back(material_buffers[j].back());
      descriptors.push_back(frame_descriptors);
    }

    shader->setDescriptors(descriptors);
    shaders.push_back(shader);
  }

  compute_bbox_thread.join();

  time = std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::system_clock::now() - begin)
             .count();
  std::cout << "OBJ load time: " << time << "(ms)" << std::endl;
}

const std::string VulkanEngine::OBJMesh::getVertexShaderString() const {
  std::stringstream return_string;

  return_string
      << "#version 450\n"
      << "#extension GL_ARB_separate_shader_objects : enable\n"
      << "layout(binding = 0) uniform UniformBufferObject {\n"
      << "  mat4 model;\n"
      << "  mat4 view;\n"
      << "  mat4 proj;\n"
      << "  vec4 pointLightPositionEnabled;\n"
      << "} ubo;\n"
      << "layout(push_constant) uniform InstanceData {\n"
      << "  mat4 model;\n"
      << "} instanceData;\n"
      << "layout(location = 0) in vec3 inPosition;\n"
      << "layout(location = 0) out vec3 outCameraPosition;\n"
      << "layout(location = 1) out vec3 outFragWorldPosition;\n"
      << "layout(location = 1) in vec3 inNormal;\n"
      << "layout(location = 2) out vec3 outNormal;\n"
      << "layout(location = 2) in vec2 inTexcoords;\n"
      << "layout(location = 3) out vec2 outTexcoords;\n"
      << "layout(location = 4) out vec4 outPointLightPositionEnabled;\n"

      << "out gl_PerVertex {\n"
      << "  vec4 gl_Position;\n"
      << "};\n"
      << "void main() {\n"
      << "  gl_Position = ubo.proj * ubo.view * instanceData.model * "
         "vec4(inPosition, "
         "1.0);\n"
      << "  outCameraPosition = vec3(inverse(ubo.view)[3]);\n"
      << "  outFragWorldPosition = vec3(instanceData.model * "
         "vec4(inPosition, 1.0));\n"
      << "  outNormal = normalize(mat3(transpose(inverse(instanceData.model))) "
         "* "
         "inNormal);\n"
      << "  outTexcoords = inTexcoords;\n"
      << "  outPointLightPositionEnabled = ubo.pointLightPositionEnabled;\n"
      << "}\n";

  return return_string.str();
}

const std::string VulkanEngine::OBJMesh::getFragmentShaderString(
    bool has_texture, bool has_alpha_texture, bool has_roughness_texture,
    bool has_metallic_texture, bool has_normal_texture,
    bool has_emissive_texture) const {
  std::stringstream return_string;

  return_string << "#version 450\n"
                << "#extension GL_ARB_separate_shader_objects : enable\n"

                << "layout(location = 0) in vec3 inCameraPosition;\n"
                << "layout(location = 1) in vec3 inFragWorldPosition;\n"
                << "layout(location = 2) in vec3 inNormal;\n"
                << "layout(location = 3) in vec2 inTexcoords;\n"
                << "layout(location = 4) in vec4 inPointLightPositionEnabled;\n"
                << "layout(location = 0) out vec4 outColor;\n";

  if (has_texture) {
    return_string << "layout(binding = 1) uniform sampler2D texSampler;\n";
  }
  if (has_alpha_texture) {
    return_string << "layout(binding = 2) uniform sampler2D alphaSampler;\n";
  }
  if (has_roughness_texture) {
    return_string
        << "layout(binding = 4) uniform sampler2D roughnessSampler;\n";
  }
  if (has_metallic_texture) {
    return_string << "layout(binding = 5) uniform sampler2D metallicSampler;\n";
  }
  if (has_normal_texture) {
    return_string << "layout(binding = 6) uniform sampler2D normalSampler;\n";
  }
  if (has_emissive_texture) {
    return_string << "layout(binding = 7) uniform sampler2D emissiveSampler;\n";
  }

  return_string << "layout(std140, set = 0, binding = 3) uniform Material {\n"
                << "  vec4 ambient;\n"
                << "  vec4 diffuse;\n"
                << "  vec4 specular;\n"
                << "  float roughness;\n"
                << "  float metallic;\n"
                << "  float clearcoat;\n"
                << "  float padding;\n"
                << "  vec4 emissive;\n"
                << "} material;\n";

  return_string
      << "const float PI = 3.14159265359;\n"
      << "float DistributionGGX(vec3 N, vec3 H, float roughness) {\n"
      << "  float a = roughness * roughness;\n"
      << "  float a2 = a * a;\n"
      << "  float nDotH = max(dot(N, H), 0.0);\n"
      << "  float nDotH2 = nDotH * nDotH;\n"
      << "  float denom = nDotH2 * (a2 - 1.0) + 1.0;\n"
      << "  return a2 / (PI * denom * denom);\n"
      << "}\n"
      << "float GeometrySchlickGGX(float nDotV, float roughness) {\n"
      << "  float r = roughness + 1.0;\n"
      << "  float k = (r * r) / 8.0;\n"
      << "  return nDotV / (nDotV * (1.0 - k) + k);\n"
      << "}\n"
      << "float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {\n"
      << "  float nDotV = max(dot(N, V), 0.0);\n"
      << "  float nDotL = max(dot(N, L), 0.0);\n"
      << "  return GeometrySchlickGGX(nDotV, roughness) * "
         "GeometrySchlickGGX(nDotL, roughness);\n"
      << "}\n"
      << "vec3 FresnelSchlick(float cosTheta, vec3 F0) {\n"
      << "  return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), "
         "5.0);\n"
      << "}\n"
      << "vec3 GetWorldNormal(vec3 worldPosition, vec3 geometricNormal) {\n";
  if (has_normal_texture) {
    return_string
        << "  vec3 tangentNormal = "
           "texture(normalSampler, inTexcoords).xyz * 2.0 - 1.0;\n"
        << "  vec3 N = normalize(geometricNormal);\n"
        << "  vec3 dp1 = dFdx(worldPosition);\n"
        << "  vec3 dp2 = dFdy(worldPosition);\n"
        << "  vec2 duv1 = dFdx(inTexcoords);\n"
        << "  vec2 duv2 = dFdy(inTexcoords);\n"
        << "  vec3 dp2perp = cross(dp2, N);\n"
        << "  vec3 dp1perp = cross(N, dp1);\n"
        << "  vec3 T = dp2perp * duv1.x + dp1perp * duv2.x;\n"
        << "  vec3 B = dp2perp * duv1.y + dp1perp * duv2.y;\n"
        << "  float invMax = inversesqrt(max(dot(T, T), dot(B, B)));\n"
        << "  mat3 TBN = mat3(T * invMax, B * invMax, N);\n"
        << "  return normalize(TBN * tangentNormal);\n";
  } else {
    return_string << "  return normalize(geometricNormal);\n";
  }
  return_string << "}\n"
                << "void main() {\n";
  if (has_texture) {
    return_string << "  vec4 texColor = texture(texSampler, inTexcoords);\n";
  } else {
    return_string << "  vec4 texColor = vec4(1.0);\n";
  }
  return_string << "  float alpha = texColor.a * material.diffuse.a;\n";
  if (has_alpha_texture) {
    return_string << "  alpha *= texture(alphaSampler, inTexcoords).r;\n";
  }
  return_string << "  if (alpha <= 0.001) discard;\n"
                << "  vec3 albedo = texColor.rgb * material.diffuse.rgb;\n"
                << "  float roughness = material.roughness;\n";
  if (has_roughness_texture) {
    return_string
        << "  roughness *= texture(roughnessSampler, inTexcoords).r;\n";
  }
  if (has_metallic_texture) {
    return_string << "  float metallic = material.metallic * "
                     "texture(metallicSampler, inTexcoords).r;\n";
  } else {
    return_string << "  float metallic = material.metallic;\n";
  }
  return_string
      << "  roughness = clamp(max(roughness, 0.045), 0.045, 1.0);\n"
      << "  metallic = clamp(metallic, 0.0, 1.0);\n"
      << "  vec3 N = GetWorldNormal(inFragWorldPosition, inNormal);\n"
      << "  vec3 V = normalize(inCameraPosition - inFragWorldPosition);\n"
      << "  vec3 F0 = mix(vec3(0.04), albedo, metallic);\n"
      << "  vec3 Lo = vec3(0.0);\n"
      << "  vec3 lightDir = normalize(vec3(0.0, 1.0, 1.0));\n"
      << "  vec3 H = normalize(V + lightDir);\n"
      << "  float nDotL = max(dot(N, lightDir), 0.0);\n"
      << "  if (nDotL > 0.0) {\n"
      << "    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);\n"
      << "    float D = DistributionGGX(N, H, roughness);\n"
      << "    float G = GeometrySmith(N, V, lightDir, roughness);\n"
      << "    vec3 specular = D * G * F /\n"
      << "                    (4.0 * max(dot(N, V), 0.0) * nDotL + 0.001);\n"
      << "    vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);\n"
      << "    Lo += (kD * albedo / PI + specular) * vec3(3.0) * nDotL;\n"
      << "  }\n"
      << "  if (inPointLightPositionEnabled.w > 0.5) {\n"
      << "    vec3 toPointLight = inPointLightPositionEnabled.xyz - "
         "inFragWorldPosition;\n"
      << "    float lightDistance = length(toPointLight);\n"
      << "    vec3 lightDirection = toPointLight / max(lightDistance, 0.001);\n"
      << "    vec3 pointH = normalize(V + lightDirection);\n"
      << "    float pointNDotL = max(dot(N, lightDirection), 0.0);\n"
      << "    if (pointNDotL > 0.0) {\n"
      << "      vec3 F = FresnelSchlick(max(dot(pointH, V), 0.0), F0);\n"
      << "      float D = DistributionGGX(N, pointH, roughness);\n"
      << "      float G = GeometrySmith(N, V, lightDirection, roughness);\n"
      << "      vec3 specular = D * G * F /\n"
      << "                      (4.0 * max(dot(N, V), 0.0) * pointNDotL + "
         "0.001);\n"
      << "      vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);\n"
      << "      float attenuation = 1.0 / (1.0 + 0.09 * lightDistance + "
         "0.032 * lightDistance * lightDistance);\n"
      << "      Lo += (kD * albedo / PI + specular) * vec3(3.0) * "
         "attenuation * pointNDotL;\n"
      << "    }\n"
      << "  }\n"
      << "  vec3 ambient = 0.03 * material.ambient.rgb * albedo;\n";
  if (has_emissive_texture) {
    return_string
        << "  vec3 emissive = texture(emissiveSampler, inTexcoords).rgb * "
           "material.emissive.rgb;\n";
  } else {
    return_string << "  vec3 emissive = material.emissive.rgb;\n";
  }
  return_string << "  vec3 color = ambient + Lo + emissive;\n"
                << "  color = color / (color + vec3(1.0));\n"
                << "  color = pow(color, vec3(1.0 / 2.2));\n"
                << "  outColor = vec4(color, alpha);\n"
                << "}\n";

  return return_string.str();
}
