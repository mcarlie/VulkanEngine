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

#ifndef INCLUDE_VULKANENGINE_SCENESTATE_H_
#define INCLUDE_VULKANENGINE_SCENESTATE_H_

#include <Eigen/Eigen>
#include <memory>

namespace VulkanEngine {

class Scene;

/// Contains information about the current state of the scene.
class SceneState {
 public:
  /// Constructor.
  explicit SceneState(const Scene& _scene);

  const Scene& getScene() const;

  /// \return The current total transformation matrix.
  const Eigen::Matrix4f getTransform() const;

  /// Set the current total transformation matrix.
  /// \param transform The transform to set
  void setTransform(const Eigen::Matrix4f& transform);

  /// \return The current total transform.
  const Eigen::Matrix4f getTotalTransform() const;

  /// \return The current view matrix.
  const Eigen::Matrix4f getViewMatrix() const;

  /// Set the current view matrix.
  void setViewMatrix(const Eigen::Matrix4f& _view_matrix);

  /// \return The current projection matrix.
  const Eigen::Matrix4f getProjectionMatrix() const;

  /// Set the current projection matrix.
  void setProjectionMatrix(const Eigen::Matrix4f& _projection_matrix);

 private:
  const Scene& scene;

  /// The current total transformation matrix.
  Eigen::Matrix4f total_transform;

  /// The current view matrix.
  Eigen::Matrix4f view_matrix;

  /// The current projection matrix.
  Eigen::Matrix4f projection_matrix;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_SCENESTATE_H_
