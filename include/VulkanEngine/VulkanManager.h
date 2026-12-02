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

#ifndef INCLUDE_VULKANENGINE_VULKANMANAGER_H_
#define INCLUDE_VULKANENGINE_VULKANMANAGER_H_

#include <VulkanEngine/Camera.h>
#include <VulkanEngine/Device.h>
#include <VulkanEngine/IndexAttribute.h>
#include <VulkanEngine/MeshBase.h>
#include <VulkanEngine/Shader.h>
#include <VulkanEngine/UniformBuffer.h>
#include <VulkanEngine/VertexAttribute.h>
#include <VulkanEngine/Window.h>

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

#include <Eigen/Eigen>
#include <iostream>
#include <memory>

namespace VulkanEngine {

// Forward decleration
template <vk::Format format, vk::ImageType image_type, vk::ImageTiling tiling,
          vk::SampleCountFlagBits  // NOLINT(whitespace/indent_namespace)
              sample_count_flags>  // NOLINT(whitespace/indent_namespace)
class Image;
class RenderPass;
class Framebuffer;
class Swapchain;

/// TODO this class is a work in progress. The current goal is to modulerize
/// this more and place functionality in seperate classes.
class VulkanManager {
 private:
  /// Constructor.
  /// Private so that an instance may only be created from getInstance().
  VulkanManager();

  /// Used for internal singleton handling.
  static std::shared_ptr<VulkanManager>& getInstanceInternal();

 public:
  /// Destructor.
  ~VulkanManager();

  /// Delete copy constructor to disallow duplicates.
  VulkanManager(const VulkanManager&) = delete;

  /// Delete assignment operator to disallow duplicates.
  void operator=(const VulkanManager&) = delete;

  /// Get the singleton instance of the VulkanManager.
  /// Creates the instance when first called.
  /// \return The singleton VulkanManager instance.
  static VulkanManager& getInstance();

  /// Reset the singleton instance.
  static void resetInstance();

  /// Destroy the singleton instance of the VulkanManager.
  static void destroyInstance();

  /// Initialize the VulkanManager.
  /// \param _window The Window instance to use with the manager.
  bool initialize(const std::shared_ptr<Window> _window);

  vk::CommandBuffer getCurrentCommandBuffer();

  bool beginFrame();

  void waitForFence();

  vk::Framebuffer getCurrentSwapchainFramebuffer();

  uint32_t getCurrentSwapchainImageIndex() const;

  /// Executes all command buffers and swaps buffers.
  void drawImage();

  std::shared_ptr<Device> getDevice() { return device; }

  vk::Instance getVkInstance() const { return vk_instance; }

  const std::shared_ptr<RenderPass> getDefaultRenderPass() const {
    return default_render_pass;
  }

  const size_t getCurrentFrame() const { return current_frame; }

  const size_t getFramesInFlight() const { return frames_in_flight; }

 private:
  bool recreateSwapchain();
  void cleanup();

  /// The main Vulkan instance
  vk::Instance vk_instance;

  /// The window instance used with the manager.
  std::shared_ptr<Window> window;

  std::shared_ptr<Device> device;
  std::shared_ptr<Swapchain> swapchain;
  std::shared_ptr<RenderPass> default_render_pass;

  size_t frames_in_flight;
  size_t current_frame;

  bool initialized;
  bool frame_started;
  bool swapchain_recreation_pending;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_VULKANMANAGER_H_
