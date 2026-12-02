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

#ifndef INCLUDE_VULKANENGINE_STAGEDBUFFERDESTINATION_H_
#define INCLUDE_VULKANENGINE_STAGEDBUFFERDESTINATION_H_

#include <VulkanEngine/BufferBase.h>
#include <VulkanEngine/SingleUsageCommandBuffer.h>

#include <vulkan/vulkan.hpp>

namespace VulkanEngine {

/// Base class for classes which are capable of being targets of a StagedBuffer.
/// insertTransferCommand is called from StagedBuffer::tranferBuffer().
class StagedBufferDestination : public BufferBase,
                                protected SingleUsageCommandBuffer {
  /// Override to handle tranferring data from a StagedBuffer to this buffer.
  /// \param command_buffers The command buffer to insert the command into.
  /// \param source_buffer The source vk::Buffer in the StagedBuffer.
  virtual void insertTransferCommand(const vk::CommandBuffer& command_buffer,
                                     const vk::Buffer& source_buffer) = 0;

  /// Override to return the required data size of the staging buffer in order
  /// to transfer all data to this buffer. \return The data size for the staging
  /// buffer.
  virtual size_t getStagingBufferSize() const = 0;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_STAGEDBUFFERDESTINATION_H_
