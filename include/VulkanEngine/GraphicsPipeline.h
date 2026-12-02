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

#ifndef INCLUDE_VULKANENGINE_GRAPHICSPIPELINE_H_
#define INCLUDE_VULKANENGINE_GRAPHICSPIPELINE_H_

#include <memory>
#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

class Shader;
class MeshBase;

/// Defines a graphics pipeline. A graphics pipelines defines the rendering of a
/// mesh with a shader and rendering configurations of the object.
class GraphicsPipeline {
 public:
  /// Contructor.
  GraphicsPipeline();

  /// Destructor.
  ~GraphicsPipeline();

  /// Bind the graphics pipeline to the current command buffer.
  void bindPipeline();

  /// Set the viewport for rendering. Defines how normalized device coordinates
  /// are converted to pixels in the framebuffer.
  /// \param x The x position of the viewport.
  /// \param y The y position of the viewport.
  /// \param width The width of the viewport.
  /// \param height The height of the viewport.
  /// \param min_depth The minimum depth to render.
  /// \param max_depth The maximum depth to render.
  void setViewPort(float x, float y, float width, float height, float min_depth,
                   float max_depth);

  /// Specify a scissor, i.e. the area in the viewport that is rendered to.
  /// \param offset_x The x offset that defines position of the scissor.
  /// \param offset_y The y offset that defines the position of the scissor.
  /// \param width The width of the scissor along x.
  /// \param height The height of the scissor along y.
  void setScissor(int32_t offset_x, int32_t offset_y, int32_t width,
                  int32_t height);

  /// Set the Vulkan cull mode for the rasterization stage.
  /// \param cull_mode The vk::CullModeFlagBits to use (e.g. eBack, eNone).
  void setCullMode(vk::CullModeFlagBits cull_mode);

  /// Create the graphics pipeline.
  /// \param mesh The mesh to render.
  /// \param shader The shader to render the mesh with.
  /// \param depth_write_enabled Whether to write fragment depth.
  void createGraphicsPipeline(const std::shared_ptr<MeshBase> mesh,
                              const std::shared_ptr<Shader> shader,
                              bool depth_write_enabled = true);

 private:
  /// Internal vulkan instance of the graphics pipeline.
  vk::Pipeline vk_graphics_pipeline;

  /// Internal vulkan instance of the viewport.
  vk::Viewport vk_viewport;

  /// Internal vulkan instance of the scissor.
  vk::Rect2D vk_scissor;

  /// Cull mode used when creating the graphics pipeline.
  vk::CullModeFlagBits vk_cull_mode{vk::CullModeFlagBits::eBack};
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_GRAPHICSPIPELINE_H_
