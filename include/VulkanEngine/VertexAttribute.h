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

#ifndef INCLUDE_VULKANENGINE_VERTEXATTRIBUTE_H_
#define INCLUDE_VULKANENGINE_VERTEXATTRIBUTE_H_

#include <VulkanEngine/Attribute.h>

#include <vector>
#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

/// Class which represents a vertex attribute.
/// \tparam T The type to use to represent data elements.
template <typename T>
class VertexAttribute : public Attribute {
 public:
  /// Constructor.
  /// \param data The vertex data which will be represented by this
  /// VertexAttribute instance. \param binding The binding index of the vertex
  /// attribute.
  VertexAttribute(const T* data, size_t _num_elements, uint32_t _location,
                  vk::Format _format);

  /// Destructor.
  virtual ~VertexAttribute();

  /// \return The Vulkan VertexInputBindingDescription for this VertexAttribute
  /// instance.
  const vk::VertexInputBindingDescription getVkVertexInputBindingDescription(
      uint32_t binding_index) const;

  /// \return All vk::VertexInputAttributeDescription for this VertexAttribute
  /// instance.
  const vk::VertexInputAttributeDescription
  getVkVertexInputAttributeDescriptions(uint32_t binding_index) const;

  /// \return The vk::Format of the VertexAttribute describing the format of the
  /// vertex data.
  vk::Format getVkFormat() const;

 private:
  /// Number representing the shader location of the VertexAttribute.
  uint32_t location;

  /// The format of the attribute's data.
  vk::Format format;
};

}  // namespace VulkanEngine

#include <VertexAttribute.cpp>  // NOLINT(build/include)

#endif  // INCLUDE_VULKANENGINE_VERTEXATTRIBUTE_H_
