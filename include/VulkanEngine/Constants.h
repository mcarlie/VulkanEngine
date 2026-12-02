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

#ifndef INCLUDE_VULKANENGINE_CONSTANTS_H_
#define INCLUDE_VULKANENGINE_CONSTANTS_H_

#include <Eigen/Eigen>

namespace VulkanEngine {

/// Contains definitions of various mathematical constants.
namespace Constants {

/// Definition of pi to use in application.
template <typename T>
constexpr T pi() {
  return static_cast<T>(3.14159265358979323846264338327950288419716939937510L);
}

/// Definition of e to use in application.
template <typename T>
constexpr T e() {
  return static_cast<T>(2.71828182845904523536028747135266249775724709369995L);
}

}  // namespace Constants

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_CONSTANTS_H_
