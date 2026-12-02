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

#ifndef INCLUDE_VULKANENGINE_UNIFORMBUFFER_H_
#define INCLUDE_VULKANENGINE_UNIFORMBUFFER_H_

#include <VulkanEngine/Buffer.h>
#include <VulkanEngine/Descriptor.h>

#include <memory>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

/// Represents a uniform buffer.
/// \tparam The data type this UniformBuffer represents.
template <typename T>
class UniformBuffer : public Buffer, public Descriptor {
 public:
  /// Constructor.
  /// \param _binding The binding index.
  /// \param _array_size For arrays, specify the array size.
  /// \param _vk_shader_stage_flags Specify which shader stages will access the
  /// buffer.
  UniformBuffer(uint32_t _binding, uint32_t _array_size = 1,
                vk::ShaderStageFlags _vk_shader_stage_flags =
                    vk::ShaderStageFlagBits::eAllGraphics);

  /// Destructor.
  virtual ~UniformBuffer();

  virtual void appendVkDescriptorSets(
      std::shared_ptr<std::vector<vk::WriteDescriptorSet>>
          write_descriptor_sets,
      std::shared_ptr<std::vector<vk::CopyDescriptorSet>> copy_descriptor_sets,
      const vk::DescriptorSet& destination_set);

 private:
  /// For arrays, specifies the array size.
  uint32_t array_size;

  std::vector<vk::DescriptorBufferInfo> vk_descriptor_buffer_infos;
};

}  // namespace VulkanEngine

#include <UniformBuffer.cpp>  // NOLINT(build/include)

#endif  // INCLUDE_VULKANENGINE_UNIFORMBUFFER_H_
