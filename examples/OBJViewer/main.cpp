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

#include <ExampleUtils.h>
#include <VulkanEngine/Camera.h>
#include <VulkanEngine/Constants.h>
#include <VulkanEngine/GLFWWindow.h>
#include <VulkanEngine/OBJMesh.h>
#include <VulkanEngine/Scene.h>
#include <VulkanEngine/ShaderImage.h>
#include <VulkanEngine/StagedBuffer.h>
#include <VulkanEngine/UniformBuffer.h>
#include <VulkanEngine/Utilities.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cxxopts.hpp>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

cxxopts::ParseResult setupProgramOptions(int argc, char** argv) {
  cxxopts::Options options("OBJViewer",
                           "Load an OBJ file and render using VulkanEngine");
  options.add_options()("o,obj", "Path to OBJ file",
                        cxxopts::value<std::string>())(
      "m,mtl", "Path where associated mtl file is",
      cxxopts::value<std::string>())("w,width", "Window width in pixels",
                                     cxxopts::value<unsigned>())(
      "h,height", "Window height in pixels", cxxopts::value<unsigned>())(
      "g,grid", "Grid side length (number of OBJ instances per row/column)",
      cxxopts::value<unsigned>()->default_value("1"))(
      "s,spacing", "Extra gap between neighboring OBJ bounding boxes",
      cxxopts::value<float>()->default_value("0.5"));

  return options.parse(argc, argv);
}

int main(int argc, char** argv) {
  auto option_result = setupProgramOptions(argc, argv);

  unsigned window_width = 1280;
  unsigned window_height = 800;
  if (option_result.count("width")) {
    window_width = option_result["width"].as<unsigned>();
  }
  if (option_result.count("height")) {
    window_height = option_result["height"].as<unsigned>();
  }

  std::string title = "OBJViewer";

  // Create the GLFW window.
  auto window = std::make_shared<VulkanEngine::GLFWWindow>(
      window_width, window_height, title, false);
  if (!window->initialize()) {
    return 1;
  }

  // Create the engine singleton.
  auto& vulkan_manager = VulkanEngine::VulkanManager::getInstance();
  if (!vulkan_manager.initialize(window)) {
    return 1;
  }

  // Create a new scene.
  auto windows = std::vector<std::shared_ptr<VulkanEngine::Window>>({window});
  auto scene = std::make_shared<VulkanEngine::Scene>(windows);

  // Load an OBJ mesh and MTL file if configured.
  // Defaults to bunny.obj if no OBJ file specified.
  std::string obj_path = "assets/bunny.obj";
  std::string mtl_path = "";
  if (option_result["obj"].count() > 0) {
    obj_path = option_result["obj"].as<std::string>();
  }
  if (option_result["mtl"].count() > 0) {
    mtl_path = option_result["mtl"].as<std::string>();
  }
  const unsigned grid_size = option_result["grid"].as<unsigned>();
  const float extra_spacing = option_result["spacing"].as<float>();
  if (grid_size == 0 || !std::isfinite(extra_spacing) || extra_spacing < 0.0f) {
    std::cerr << "Grid size must be positive and spacing must be finite and "
                 "non-negative."
              << std::endl;
    return 1;
  }

  const size_t grid_side = static_cast<size_t>(grid_size);
  const size_t max_grid_side = std::numeric_limits<size_t>::max() / grid_side;
  if (grid_side > max_grid_side) {
    std::cerr << "Grid contains too many OBJ instances for this platform."
              << std::endl;
    return 1;
  }
  const size_t grid_count = grid_side * grid_side;
  if (grid_count > std::vector<Eigen::Matrix4f>().max_size()) {
    std::cerr << "Grid contains too many OBJ instances for this platform."
              << std::endl;
    return 1;
  }

  std::shared_ptr<VulkanEngine::OBJMesh> obj_mesh;
  std::shared_ptr<VulkanEngine::Camera> camera;
  try {
    auto obj_file_system_path = std::filesystem::path(obj_path);
    const auto material_file_system_path = std::filesystem::path(mtl_path);
    obj_mesh = std::make_shared<VulkanEngine::OBJMesh>(
        obj_file_system_path, material_file_system_path);
    const auto bounding_box = obj_mesh->getBoundingBox();
    const auto bbox_size = bounding_box.max - bounding_box.min;
    const auto center = (bounding_box.max + bounding_box.min) * 0.5f;
    const float max_dimension =
        std::max({bbox_size.x(), bbox_size.y(), bbox_size.z()});
    if (max_dimension <= 0.0f) {
      throw std::runtime_error("OBJ has an empty or degenerate bounding box.");
    }

    const float mesh_scale = 1.5f / max_dimension;
    const float cell_spacing =
        std::max(bbox_size.x(), bbox_size.y()) * mesh_scale + extra_spacing;
    const float grid_center = static_cast<float>(grid_size - 1) * 0.5f;
    const float scaled_half_width = bbox_size.x() * mesh_scale * 0.5f;
    const float scaled_half_height = bbox_size.y() * mesh_scale * 0.5f;
    const float scaled_half_depth = bbox_size.z() * mesh_scale * 0.5f;
    const float half_grid_width =
        grid_center * cell_spacing + scaled_half_width;
    const float half_grid_height =
        grid_center * cell_spacing + scaled_half_height;
    const float aspect = static_cast<float>(window->getFramebufferWidth()) /
                         static_cast<float>(window->getFramebufferHeight());
    const float tan_half_vertical_fov =
        std::tan(VulkanEngine::Constants::pi<float>() * 45.0f / 360.0f);
    const float tan_half_horizontal_fov = tan_half_vertical_fov * aspect;
    const float camera_distance =
        1.15f * std::max(half_grid_height / tan_half_vertical_fov,
                         half_grid_width / tan_half_horizontal_fov) +
        scaled_half_depth;

    camera = std::make_shared<VulkanEngine::Camera>(
        Eigen::Vector3f::Zero(), Eigen::Vector3f(0.0f, 1.0f, 0.0f), 0.1f,
        std::max(1000.0f, camera_distance * 4.0f), 45.0f,
        window->getFramebufferWidth(), window->getFramebufferHeight());
    camera->setTransform(
        Eigen::Affine3f(Eigen::Translation3f(0.0f, 0.0f, camera_distance))
            .matrix());

    std::vector<Eigen::Matrix4f> instance_transforms;
    instance_transforms.reserve(grid_count);
    for (unsigned row = 0; row < grid_size; ++row) {
      for (unsigned column = 0; column < grid_size; ++column) {
        auto transform = Eigen::Affine3f::Identity();
        transform.scale(mesh_scale);
        transform.translation() -= center * mesh_scale;
        transform.translation().x() +=
            (static_cast<float>(column) - grid_center) * cell_spacing;
        transform.translation().y() +=
            (grid_center - static_cast<float>(row)) * cell_spacing;
        instance_transforms.push_back(transform.matrix());
      }
    }
    obj_mesh->setInstanceTransforms(instance_transforms);
    scene->addChildren({camera, obj_mesh});

    title += " (" + obj_file_system_path.filename().string() + ")";
    title += " - " + std::to_string(grid_count) + " objects";
  } catch (const std::exception& e) {
    std::cerr << "Failed to load obj mesh: " << e.what() << std::endl;
    return 1;
  } catch (...) {
    std::cerr << "An unknown exception occurred when loading obj mesh."
              << std::endl;
    return 1;
  }

  const auto keyboard_input = window->getKeyboardInput();
  CameraModeController camera_mode_controller;

  auto start_time = std::chrono::steady_clock::now();
  auto frame_rate_start_time = start_time;

  // Main scene loop.
  unsigned frame_count = 0;
  Eigen::Vector2d prev_mouse_position = {0.0, 0.0};
  bool point_light_enabled = false;
  bool f_key_down = false;
  while (!window->shouldClose()) {
    if (keyboard_input.get()) {
      const auto f_key_status = keyboard_input->getLastKeyStatus(GLFW_KEY_F);
      const bool f_key_is_down =
          f_key_status == VulkanEngine::KeyboardInput::PRESSED ||
          f_key_status == VulkanEngine::KeyboardInput::REPEAT;
      if (f_key_is_down && !f_key_down) {
        point_light_enabled = !point_light_enabled;
      }
      f_key_down = f_key_is_down;

      if (obj_mesh) {
        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed_seconds =
            current_time - start_time;
        const bool first_person_enabled = camera_mode_controller.update(
            keyboard_input, window->getMouseInput(), camera,
            static_cast<float>(elapsed_seconds.count()));

        start_time = std::chrono::steady_clock::now();

        std::chrono::duration<double> frame_rate_elapsed_time =
            current_time - frame_rate_start_time;
        if (frame_rate_elapsed_time >= std::chrono::seconds(1)) {
          double frame_rate = static_cast<double>(frame_count) /
                              frame_rate_elapsed_time.count();
          window->setTitle(title + " " +
                           std::to_string(static_cast<int>(frame_rate)) +
                           " fps");
          frame_count = 0;
          frame_rate_start_time = std::chrono::steady_clock::now();
        }

        auto matrix = obj_mesh->getTransform();
        Eigen::Transform<float, 3, Eigen::Affine> transform(matrix);

        const auto& mouse_input = window->getMouseInput();
        const auto mouse_position = mouse_input->getPosition();

        if (!first_person_enabled && mouse_input->leftButtonPressed()) {
          auto mouse_movement = -(mouse_position - prev_mouse_position) * 0.01;

          auto rotation_x =
              Eigen::AngleAxisf(mouse_movement.x(), Eigen::Vector3f::UnitY());
          auto rotation_y =
              Eigen::AngleAxisf(mouse_movement.y(), Eigen::Vector3f::UnitX());
          auto rotation = rotation_x * rotation_y;
          transform = transform.inverse();
          transform.rotate(rotation);
          transform = transform.inverse();
        }
        prev_mouse_position = mouse_position;

        if (!first_person_enabled) {
          const auto scroll_offset_2d = mouse_input->getScrollOffset();
          if (scroll_offset_2d.y() != 0.0) {
            Eigen::Vector3f position = camera->getTransform().block<3, 1>(0, 3);
            Eigen::Vector3f look_at = camera->getLookAt();
            Eigen::Vector3f direction = (look_at - position).normalized();
            float zoom_speed = 0.1f;
            float zoom_amount = -scroll_offset_2d.y() * zoom_speed;
            Eigen::Vector3f new_position = position + direction * zoom_amount;
            camera->setTransform(
                Eigen::Affine3f(Eigen::Translation3f(new_position)).matrix());
          }
        }

        obj_mesh->setTransform(transform.matrix());

        if (!first_person_enabled) {
          moveCamera(keyboard_input, camera);
        }
      }
    }

    const Eigen::Vector3f camera_position =
        camera->getTransform().block<3, 1>(0, 3);
    if (obj_mesh) {
      obj_mesh->setPointLight(camera_position, point_light_enabled);
    }
    scene->update();
    vulkan_manager.drawImage();
    ++frame_count;
  }

  return 0;
}
