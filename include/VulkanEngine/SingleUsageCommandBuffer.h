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

#ifndef INCLUDE_VULKANENGINE_SINGLEUSAGECOMMANDBUFFER_H_
#define INCLUDE_VULKANENGINE_SINGLEUSAGECOMMANDBUFFER_H_

#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

/// Class which provides the ability to generate vulkan command buffer for one
/// time recording and submission.
/// TODO Make this a specialization of a generic command buffer class
class SingleUsageCommandBuffer {
 public:
  /// Creates and starts recording the command buffer.
  void beginSingleUsageCommandBuffer();

  /// Stops recording and submits the command buffer.
  void endSingleUsageCommandBuffer();

  /// The single use command buffer.
  vk::CommandBuffer single_use_command_buffer;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_SINGLEUSAGECOMMANDBUFFER_H_
