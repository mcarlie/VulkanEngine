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

#ifndef INCLUDE_VULKANENGINE_SCENEOBJECT_H_
#define INCLUDE_VULKANENGINE_SCENEOBJECT_H_

#include <VulkanEngine/SceneState.h>

#include <memory>
#include <vector>

namespace VulkanEngine {

/// Represents an object in a scene.
class SceneObject {
 public:
  /// Contructor.
  SceneObject();

  /// Add child SceneObject instances which will inherit the transformation of
  /// this SceneObject. \param _children The children to add.
  void addChildren(const std::vector<std::shared_ptr<SceneObject>>& _children);

  /// Get the current local transformation matrix.
  /// \return The current local transformation matrix
  const Eigen::Matrix4f getTransform() const;

  /// Set the current local transformation matrix.
  /// \param _transform The desired local transformation matrix.
  void setTransform(const Eigen::Matrix4f& _transform);

 protected:
  /// Update this scene object.
  /// \param scene_state Contains information about the current state of the
  /// scene.
  virtual void preUpdate(std::shared_ptr<SceneState> scene_state);

  /// Update this scene object.
  /// \param scene_state Contains information about the current state of the
  /// scene.
  virtual void update(std::shared_ptr<SceneState> scene_state);

  /// Update this scene object.
  /// \param scene_state Contains information about the current state of the
  /// scene.
  virtual void postUpdate(std::shared_ptr<SceneState> scene_state);

  /// The transformation matrix of this SceneObject.
  /// By default it is set to identity.
  Eigen::Matrix4f transform;

 private:
  /// Contains any children of this scene object.
  std::vector<std::shared_ptr<SceneObject>> children;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_SCENEOBJECT_H_
