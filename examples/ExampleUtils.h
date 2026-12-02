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

#ifndef EXAMPLES_EXAMPLEUTILS_H_
#define EXAMPLES_EXAMPLEUTILS_H_

#include <GLFW/glfw3.h>
#include <VulkanEngine/Camera.h>
#include <VulkanEngine/KeyboardInput.h>
#include <VulkanEngine/MouseInput.h>

#include <Eigen/Eigen>
#include <algorithm>
#include <cmath>
#include <memory>

/// Move camera based on keyboard input.
/// Controls:
/// - W/S: forward/back
/// - A/D: left/right
/// - Z/X: up/down
/// \param keyboard_input The keyboard input handler.
/// \param camera The camera to move.
/// \param speed Movement speed factor (default 0.03).
inline void moveCamera(
    std::shared_ptr<VulkanEngine::KeyboardInput> keyboard_input,
    std::shared_ptr<VulkanEngine::Camera> camera, float speed = 0.03f) {
  const auto key_w = keyboard_input->getLastKeyStatus(GLFW_KEY_W);
  const auto key_a = keyboard_input->getLastKeyStatus(GLFW_KEY_A);
  const auto key_s = keyboard_input->getLastKeyStatus(GLFW_KEY_S);
  const auto key_d = keyboard_input->getLastKeyStatus(GLFW_KEY_D);
  const auto key_z = keyboard_input->getLastKeyStatus(GLFW_KEY_Z);
  const auto key_x = keyboard_input->getLastKeyStatus(GLFW_KEY_X);

  Eigen::Vector3f camera_movement = {0.0f, 0.0f, 0.0f};

  if (key_a == VulkanEngine::KeyboardInput::PRESSED ||
      key_a == VulkanEngine::KeyboardInput::REPEAT) {
    camera_movement(0) -= speed;
  }
  if (key_d == VulkanEngine::KeyboardInput::PRESSED ||
      key_d == VulkanEngine::KeyboardInput::REPEAT) {
    camera_movement(0) += speed;
  }
  if (key_z == VulkanEngine::KeyboardInput::PRESSED ||
      key_z == VulkanEngine::KeyboardInput::REPEAT) {
    camera_movement(1) -= speed;
  }
  if (key_x == VulkanEngine::KeyboardInput::PRESSED ||
      key_x == VulkanEngine::KeyboardInput::REPEAT) {
    camera_movement(1) += speed;
  }
  if (key_w == VulkanEngine::KeyboardInput::PRESSED ||
      key_w == VulkanEngine::KeyboardInput::REPEAT) {
    camera_movement(2) -= speed;
  }
  if (key_s == VulkanEngine::KeyboardInput::PRESSED ||
      key_s == VulkanEngine::KeyboardInput::REPEAT) {
    camera_movement(2) += speed;
  }

  camera->setLookAt(camera->getLookAt() + camera_movement);
  camera->setTransform(Eigen::Affine3f(Eigen::Translation3f(camera_movement) *
                                       Eigen::Affine3f(camera->getTransform()))
                           .matrix());
}

/// Handles the optional first-person camera controls shared by the examples.
class CameraModeController {
 public:
  /// Updates the camera and returns true while first-person mode is active.
  bool update(std::shared_ptr<VulkanEngine::KeyboardInput> keyboard_input,
              std::shared_ptr<VulkanEngine::MouseInput> mouse_input,
              std::shared_ptr<VulkanEngine::Camera> camera,
              float delta_seconds) {
    const auto c_key_status = keyboard_input->getLastKeyStatus(GLFW_KEY_C);
    const bool c_key_is_down =
        c_key_status == VulkanEngine::KeyboardInput::PRESSED ||
        c_key_status == VulkanEngine::KeyboardInput::REPEAT;
    if (c_key_is_down && !c_key_down) {
      first_person_enabled = !first_person_enabled;
      previous_mouse_valid = false;
    }
    c_key_down = c_key_is_down;

    const Eigen::Vector2d mouse_position = mouse_input->getPosition();
    if (first_person_enabled) {
      updateLook(camera, mouse_input, mouse_position);
      updateMovement(keyboard_input, camera, delta_seconds);
    }
    previous_mouse_position = mouse_position;
    return first_person_enabled;
  }

 private:
  void updateLook(std::shared_ptr<VulkanEngine::Camera> camera,
                  std::shared_ptr<VulkanEngine::MouseInput> mouse_input,
                  const Eigen::Vector2d& mouse_position) {
    if (!mouse_input->leftButtonPressed()) {
      previous_mouse_valid = false;
      return;
    }
    if (!previous_mouse_valid) {
      previous_mouse_position = mouse_position;
      previous_mouse_valid = true;
      return;
    }

    const Eigen::Vector2d mouse_delta =
        mouse_position - previous_mouse_position;
    const Eigen::Vector3f position = camera->getTransform().block<3, 1>(0, 3);
    Eigen::Vector3f forward = camera->getLookAt() - position;
    if (forward.squaredNorm() < 1e-8f) {
      forward = Eigen::Vector3f(0.0f, 0.0f, -1.0f);
    } else {
      forward.normalize();
    }

    const Eigen::Vector3f up = camera->getUpVector().normalized();
    constexpr float mouse_sensitivity = 0.0025f;
    constexpr float max_pitch = 1.55334306f;
    Eigen::Vector3f yawed_forward =
        Eigen::AngleAxisf(
            -static_cast<float>(mouse_delta.x()) * mouse_sensitivity, up) *
        forward;
    Eigen::Vector3f right = yawed_forward.cross(up);
    if (right.squaredNorm() < 1e-8f) {
      right = Eigen::Vector3f::UnitX();
    } else {
      right.normalize();
    }
    const float current_pitch =
        std::asin(std::clamp(yawed_forward.dot(up), -1.0f, 1.0f));
    const float target_pitch = std::clamp(
        current_pitch - static_cast<float>(mouse_delta.y()) * mouse_sensitivity,
        -max_pitch, max_pitch);
    forward =
        Eigen::AngleAxisf(target_pitch - current_pitch, right) * yawed_forward;
    camera->setLookAt(position + forward);
  }

  void updateMovement(
      std::shared_ptr<VulkanEngine::KeyboardInput> keyboard_input,
      std::shared_ptr<VulkanEngine::Camera> camera, float delta_seconds) {
    const Eigen::Vector3f position = camera->getTransform().block<3, 1>(0, 3);
    Eigen::Vector3f forward = camera->getLookAt() - position;
    if (forward.squaredNorm() < 1e-8f) {
      forward = Eigen::Vector3f(0.0f, 0.0f, -1.0f);
    } else {
      forward.normalize();
    }

    Eigen::Vector3f right = forward.cross(Eigen::Vector3f::UnitY());
    if (right.squaredNorm() < 1e-8f) {
      right = Eigen::Vector3f::UnitX();
    } else {
      right.normalize();
    }

    const auto is_down = [&keyboard_input](int key) {
      const auto status = keyboard_input->getLastKeyStatus(key);
      return status == VulkanEngine::KeyboardInput::PRESSED ||
             status == VulkanEngine::KeyboardInput::REPEAT;
    };

    Eigen::Vector3f movement = Eigen::Vector3f::Zero();
    if (is_down(GLFW_KEY_W)) {
      movement += forward;
    }
    if (is_down(GLFW_KEY_S)) {
      movement -= forward;
    }
    if (is_down(GLFW_KEY_D)) {
      movement += right;
    }
    if (is_down(GLFW_KEY_A)) {
      movement -= right;
    }
    if (is_down(GLFW_KEY_E)) {
      movement += Eigen::Vector3f::UnitY();
    }
    if (is_down(GLFW_KEY_Q)) {
      movement -= Eigen::Vector3f::UnitY();
    }

    if (movement.squaredNorm() == 0.0f) {
      return;
    }

    constexpr float movement_speed = 3.0f;
    const float frame_time = std::clamp(delta_seconds, 0.0f, 0.1f);
    const Eigen::Vector3f displacement =
        movement.normalized() * movement_speed * frame_time;

    Eigen::Matrix4f transform = camera->getTransform();
    transform.block<3, 1>(0, 3) += displacement;
    camera->setTransform(transform);
    camera->setLookAt(camera->getLookAt() + displacement);
  }

  bool first_person_enabled = false;
  bool c_key_down = false;
  bool previous_mouse_valid = false;
  Eigen::Vector2d previous_mouse_position = Eigen::Vector2d::Zero();
};

#endif  // EXAMPLES_EXAMPLEUTILS_H_
