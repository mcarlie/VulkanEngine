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

#ifndef INCLUDE_VULKANENGINE_MOUSEINPUT_H_
#define INCLUDE_VULKANENGINE_MOUSEINPUT_H_

#include <Eigen/Eigen>

namespace VulkanEngine {

class GLFWWindow;

/// Class which can be used to get input from the mouse
class MouseInput {
  friend class Window;

 public:
  /// Constructor.
  MouseInput();

  /// Destructor.
  ~MouseInput();

  /// Get the current position of the mouse
  /// \return X and Y coordinates of the mouse position.
  Eigen::Vector2d getPosition();

  /// Get the current scroll offset mouse
  /// \return Horizontal and vertical scroll offsets.
  Eigen::Vector2d getScrollOffset();

  /// \return True if the left mouse button is currently pressed
  bool leftButtonPressed();

 private:
  /// Set the position of the mouse
  /// \param _xpos The x position of the mouse
  /// \param _ypos The y position of the mouse
  void setPosition(double _xpos, double _ypos);

  /// Set the position of the mouse
  /// \param _xpos The x position of the mouse
  /// \param _ypos The y position of the mouse
  void setScrollOffset(double xoffset, double yoffset);

  /// Set the current status of the mouse buttons
  void setButtons(bool left, bool right, bool middle);

  /// The x position of the mouse
  double xpos;

  /// The y position of the mouse
  double ypos;

  /// Current scroll offset along x
  double scroll_offset_x;

  /// Current scroll offset along y
  double scroff_offset_y;

  /// The previous x position of the mouse
  double previous_x_pos;

  /// The previous y position of the mouse
  double previous_y_pos;

  /// True if the left button is pressed
  bool left_button_pressed;

  /// True if the right button is pressed
  bool right_button_pressed;

  /// True if the middle button is pressed
  bool middle_button_pressed;
};

}  // namespace VulkanEngine

#endif  // INCLUDE_VULKANENGINE_MOUSEINPUT_H_
