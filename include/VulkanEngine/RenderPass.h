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

#ifndef INCLUDE_VULKANENGINE_RENDERPASS_H_
#define INCLUDE_VULKANENGINE_RENDERPASS_H_

#include <VulkanEngine/Image.h>
#include <VulkanEngine/VulkanManager.h>

#include <cstdint>
#include <memory>
#include <vector>

// Forward decleration.
class Image;

/// TODO development of this class is in progress.
namespace VulkanEngine {
class RenderPass {
 public:
  using DepthStencilImageAttachment =
      Image<vk::Format::eD32SfloatS8Uint, vk::ImageType::e2D,
            vk::ImageTiling::eOptimal, vk::SampleCountFlagBits::e4>;

  using ColorAttachment =
      Image<vk::Format::eB8G8R8A8Unorm, vk::ImageType::e2D,
            vk::ImageTiling::eOptimal, vk::SampleCountFlagBits::e4>;

 public:
  RenderPass(uint32_t _width, uint32_t _height);

  ~RenderPass();

  const vk::RenderPass& getVkRenderPass() const;

  const std::shared_ptr<DepthStencilImageAttachment> getDepthStencilAttachment()
      const {
    return depth_stencil_attachment;
  }

  const std::shared_ptr<ColorAttachment> getColorAttachment() const {
    return color_attachment;
  }

  /// Begin the RenderPass.
  void begin();

  /// End the RenderPass.
  void end();

 private:
  std::shared_ptr<DepthStencilImageAttachment> depth_stencil_attachment;

  std::shared_ptr<ColorAttachment> color_attachment;

  vk::RenderPass vk_render_pass;

  uint32_t width;
  uint32_t height;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_RENDERPASS_H_
