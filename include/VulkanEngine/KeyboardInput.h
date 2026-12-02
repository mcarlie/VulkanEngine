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

#ifndef INCLUDE_VULKANENGINE_KEYBOARDINPUT_H_
#define INCLUDE_VULKANENGINE_KEYBOARDINPUT_H_

#include <map>

namespace VulkanEngine {

/// Class which provides ability to read keyboard input from windowing system.
class KeyboardInput {
  friend class Window;

 public:
  /// Represents different states that keys can be in.
  enum KeyStatus { PRESSED, RELEASED, REPEAT, NO_STATUS };

  /// Contains information about a particular key.
  struct KeyInfo {
    /// The current status of the key.
    KeyStatus status;

    /// The windowing system specific key id.
    int key_id;
  };

  /// Get the last status of the key provided.
  /// \param key_id The windowing system specific key id.
  /// \return The status of the provided key.
  const KeyStatus getLastKeyStatus(int key_id);

 private:
  /// Maps key scancodes to KeyInfo instances.
  std::map<int, KeyInfo> key_status_map;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_KEYBOARDINPUT_H_
