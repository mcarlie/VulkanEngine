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

#ifndef INCLUDE_VULKANENGINE_ATTRIBUTE_H_
#define INCLUDE_VULKANENGINE_ATTRIBUTE_H_

#include <VulkanEngine/StagedBuffer.h>

#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

/// Abstract base class for shader attributes
class Attribute : public StagedBuffer<Buffer> {
 public:
  /// Constructor.
  /// \param _num_elements The number of elements in this attribute buffer
  /// \param _element_size The size of a single element in the attribute buffer
  /// \param flags The attribute's vk::BufferUsageFlags
  Attribute(size_t _num_elements, size_t _element_size,
            vk::BufferUsageFlags flags);

  /// Destructor.
  ~Attribute();

  /// \return The number of elements in this Attribute.
  size_t getNumElements() const;

 protected:
  /// The number of elements in this attribute.
  size_t num_elements;

  /// The data size of the elements which this attribute is represented by.
  size_t element_size;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_ATTRIBUTE_H_
