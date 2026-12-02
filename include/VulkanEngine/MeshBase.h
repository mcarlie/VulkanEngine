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

#ifndef INCLUDE_VULKANENGINE_MESHBASE_H_
#define INCLUDE_VULKANENGINE_MESHBASE_H_

#include <VulkanEngine/BoundingBox.h>
#include <VulkanEngine/Shader.h>

#include <memory>

namespace VulkanEngine {

/// Base class for Mesh specializations.
class MeshBase {
 public:
  /// Constructor.
  MeshBase();

  /// Destructor.
  ~MeshBase();

  /// \return The vk::PipelineVertexInputStateCreateInfo instance describing the
  /// attributes that consitute the Mesh.
  virtual const vk::PipelineVertexInputStateCreateInfo&
  createVkPipelineVertexInputStateCreateInfo() = 0;

  /// \return The vk::PipelineInputAssemblyStateCreateInfo describing how to
  /// handle the input assembly stage for the Mesh.
  virtual const vk::PipelineInputAssemblyStateCreateInfo&
  createVkPipelineInputAssemblyStateCreateInfo() = 0;

  /// Start transfer of data belonging to all associated VertexAttribute
  /// instances from staging buffer to vertex buffer memory. \param
  /// command_buffer The vk::CommandBuffer to insert the commands into.
  ///                       If none is provided a vk::CommandBuffer
  ///                       will be allocated and executed automatically.
  virtual void transferBuffers(
      const vk::CommandBuffer& command_buffer = nullptr) = 0;

  /// Bind VertexBuffers in this Mesh which will be used for rendering.
  /// \param command_buffer The vk::CommandBuffer to insert the commands into.
  virtual void bindVertexBuffers(const vk::CommandBuffer& command_buffer) = 0;

  /// Bind the index buffer of this Mesh.
  /// \param command_buffer The vk::CommandBuffer to insert the commands into.
  virtual void bindIndexBuffer(const vk::CommandBuffer& command_buffer) = 0;

  /// Insert drawing commands.
  /// \param command_buffer The vk::CommandBuffer to insert the commands into.
  virtual void draw(const vk::CommandBuffer& command_buffer) = 0;

  template <typename PositionType>
  const BoundingBox<PositionType>& getBoundingBox() const {
    return *static_cast<const BoundingBox<PositionType>*>(bounding_box.get());
  }

 protected:
  /// The Mesh's bounding box.
  std::shared_ptr<BoundingBoxBase> bounding_box;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_MESHBASE_H_
