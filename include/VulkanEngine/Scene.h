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

#ifndef INCLUDE_VULKANENGINE_SCENE_H_
#define INCLUDE_VULKANENGINE_SCENE_H_

#include <VulkanEngine/SceneObject.h>
#include <VulkanEngine/Window.h>

#include <memory>
#include <vector>

namespace VulkanEngine {

class Scene : public SceneObject {
 public:
  /// Constructor.
  explicit Scene(const std::vector<std::shared_ptr<Window>>& _windows);

  /// Destructor.
  virtual ~Scene();

  /// Update the scene object.
  void update();

  /// Get the currently active window.
  const std::shared_ptr<Window> getActiveWindow() const;

 private:
  /// \param scene_state Contains information about the current state of the
  /// scene.
  void update(std::shared_ptr<SceneState> scene_state) override;

  /// The current state of the scene.
  std::shared_ptr<SceneState> state_instance;

  /// List of windows to render to.
  std::vector<std::shared_ptr<Window>> windows;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_SCENE_H_
