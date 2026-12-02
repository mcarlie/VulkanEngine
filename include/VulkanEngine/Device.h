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

#ifndef INCLUDE_VULKANENGINE_DEVICE_H_
#define INCLUDE_VULKANENGINE_DEVICE_H_

#include <vector>
#include <vulkan/vulkan.hpp>

// Support latest vk_mem_alloc with older Vulkan SDK headers.
#ifndef VK_API_VERSION_MAJOR
#define VK_API_VERSION_MAJOR(version) VK_VERSION_MAJOR(version)
#endif

#ifndef VK_API_VERSION_MINOR
#define VK_API_VERSION_MINOR(version) VK_VERSION_MINOR(version)
#endif

#ifndef VK_API_VERSION_PATCH
#define VK_API_VERSION_PATCH(version) VK_VERSION_PATCH(version)
#endif
#include <vk_mem_alloc.h>

namespace VulkanEngine {

/// Class which represents a Device with vulkan support.
/// TODO this class is in development and unfinished.
class Device {
 public:
  /// Constructor.
  Device();

  /// Destructor.
  ~Device();

  const vk::Device& getVkDevice() const;

  void destroyCommandBuffers();

  void waitIdle();

  vk::CommandBuffer getCommandBuffer(size_t index);

  const VmaAllocator& getVmaAllocator();

  vk::CommandPool getVkCommandPool();

  vk::Queue getVkGraphicsQueue();

  void beginSingleUsageCommandBuffer();

  void endSingleUsageCommandBuffer();

 private:
  int graphics_queue_family_index;
  vk::Device vk_device;
  VmaAllocator vma_allocator;
  vk::Queue vk_graphics_queue;
  vk::CommandPool vk_command_pool;
  std::vector<vk::CommandBuffer> vk_command_buffers;
  vk::CommandBuffer single_use_command_buffer;
  VULKAN_HPP_DEFAULT_DISPATCHER_TYPE vk_dispatch_loader_dynamic;

#ifdef ENABLE_VULKAN_VALIDATION
  vk::DebugUtilsMessengerEXT vk_debug_utils_messenger;

  static VKAPI_ATTR VkBool32 VKAPI_CALL
  debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT message_severity,
                VkDebugUtilsMessageTypeFlagsEXT message_type,
                const VkDebugUtilsMessengerCallbackDataEXT* callback_data,
                void* user_data);
#endif
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_DEVICE_H_
