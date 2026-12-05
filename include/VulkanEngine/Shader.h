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

#ifndef INCLUDE_VULKANENGINE_SHADER_H_
#define INCLUDE_VULKANENGINE_SHADER_H_

#include <VulkanEngine/Descriptor.h>
#include <VulkanEngine/ShaderModule.h>

#include <vector>

namespace VulkanEngine {

/// Class which encapsulates a single shader consisting of several ShaderModule
/// instances.
class Shader {
 public:
  /// Constructor.
  /// \param shader_modules ShaderModule instances to use in this shader.
  explicit Shader(
      const std::vector<std::shared_ptr<ShaderModule>>& _shader_modules);

  /// Destructor.
  ~Shader();

  /// Set descriptors for this shader, such as images and buffers.
  /// \param _descriptors List of descriptors to set.
  void setDescriptors(
      const std::vector<std::vector<std::shared_ptr<Descriptor>>>&
          _descriptors);

  /// Set push-constant ranges used by this shader's pipeline layout.
  void setPushConstantRanges(
      const std::vector<vk::PushConstantRange>& _push_constant_ranges);

  /// Bind a set of descriptors to an index.
  /// \param command_buffer Command buffer used for binding.
  /// \param descriptor_set_index The index to bind to.
  void bindDescriptorSet(const vk::CommandBuffer& command_buffer,
                         uint32_t descriptor_set_index);

  /// \return Vulkan PipelineShaderStageCreateInfo instances.
  const std::vector<vk::PipelineShaderStageCreateInfo>& getVkShaderStages()
      const;

  /// \return Vulkan PipelineLayout instances.
  const vk::PipelineLayout createVkPipelineLayout();

 private:
  /// List of ShaderStages for this shader.
  std::vector<vk::PipelineShaderStageCreateInfo> shader_stages;

  /// ShaderModule instances for this shader.
  std::vector<std::shared_ptr<ShaderModule>> shader_modules;

  /// All Descriptor objects used in this shader.
  std::vector<std::vector<std::shared_ptr<Descriptor>>> descriptors;

  /// Vulkan descriptor pool
  vk::DescriptorPool vk_descriptor_pool;

  /// Vulkan DescriptorSetLayout.
  std::vector<vk::DescriptorSetLayout> vk_descriptor_set_layouts;

  /// List of Vulkan DescriptorSets
  std::vector<vk::DescriptorSet> vk_descriptor_sets;

  /// Vulkan PipelineLayout.
  vk::PipelineLayout vk_pipeline_layout;

  /// Push constant ranges used by the pipeline layout.
  std::vector<vk::PushConstantRange> push_constant_ranges;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_SHADER_H_
