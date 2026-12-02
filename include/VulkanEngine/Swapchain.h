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

#ifndef INCLUDE_VULKANENGINE_SWAPCHAIN_H_
#define INCLUDE_VULKANENGINE_SWAPCHAIN_H_

#include <VulkanEngine/RenderPass.h>
#include <VulkanEngine/VulkanManager.h>
#include <VulkanEngine/Window.h>

#include <memory>
#include <vector>

namespace VulkanEngine {

/// Class which represents the swapchain.
class Swapchain {
 public:
  /// Constructor.
  Swapchain(uint32_t number_of_images, std::shared_ptr<Window> _window,
            std::shared_ptr<RenderPass> render_pass);

  /// Destructor.
  ~Swapchain();

  bool acquireNextImage();

  bool present();

  vk::Framebuffer getFramebuffer(size_t index);

  uint32_t getCurrentImageIndex() const;

  vk::SwapchainKHR getVkSwapChain();

  void waitForFence();

 private:
  vk::SwapchainKHR vk_swapchain;
  std::vector<vk::Image> vk_swapchain_images;
  std::vector<vk::ImageView> vk_swapchain_image_views;
  std::vector<vk::Framebuffer> vk_swapchain_framebuffers;

  std::vector<vk::Semaphore> vk_image_available_semaphores;
  std::vector<vk::Semaphore> vk_rendering_finished_semaphores;
  std::vector<vk::Fence> vk_in_flight_fences;

  std::shared_ptr<Window> window;
  uint32_t current_image_index = 0;
  bool image_acquired = false;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_SWAPCHAIN_H_
