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

#ifndef INCLUDE_VULKANENGINE_DESCRIPTOR_H_
#define INCLUDE_VULKANENGINE_DESCRIPTOR_H_

#include <memory>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

/// Base class for any classes which interface with the Vulkan resource
/// descriptor concept.
class Descriptor {
 public:
  /// Constructor.
  Descriptor(uint32_t _binding, uint32_t _desciptor_count,
             vk::DescriptorType _vk_descriptor_type,
             vk::ShaderStageFlags _vk_shader_stage_flags);

  /// Destructor.
  ~Descriptor();

  /// \return The vk::DescriptorSetLayoutBinding for this UniformBuffer.
  const vk::DescriptorSetLayoutBinding getVkDescriptorSetLayoutBinding() const;

  /// \return A vk::DescriptorPoolSize describing this descriptor for creating a
  /// descriptor pool.
  const vk::DescriptorPoolSize getVkDescriptorPoolSize() const;

  /// Appends any write descriptor sets or copy descriptor sets which belong
  /// to this Descriptor to the given vectors.
  /// \param [out] write_descriptor_sets Any vk::WriteDescriptorSets of the
  /// descriptor should be appended to this vector. \param [out]
  /// copy_descriptor_sets Any vk::CopyDescriptorSets of the descriptor should
  /// be appended to this vector. \param destination_set The destination
  /// descriptor set of the write and copy descriptor sets.
  virtual void appendVkDescriptorSets(
      std::shared_ptr<std::vector<vk::WriteDescriptorSet>>
          write_descriptor_sets,
      std::shared_ptr<std::vector<vk::CopyDescriptorSet>> copy_descriptor_sets,
      const vk::DescriptorSet& destination_set) = 0;

 protected:
  /// The binding index
  uint32_t binding;

  /// The number of descriptors represented
  uint32_t descriptor_count;

  /// The type of descriptor represented
  vk::DescriptorType vk_descriptor_type;

  // Specifies which shader stages will access the buffer
  vk::ShaderStageFlags vk_shader_stage_flags;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_DESCRIPTOR_H_
