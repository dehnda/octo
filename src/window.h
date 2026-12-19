#pragma once

#include "logger.h"
#include <memory>
#define GLFW_INCLUDE_NONE
// #include "gl.hpp"
#include <GLFW/glfw3.h>

#include <cstdint>
#include <string>

namespace octo {
struct GLFWwindowDeleter {
  void operator()(GLFWwindow *w) const noexcept {
    if (w)
      glfwDestroyWindow(w);
  }
};

class Window {
private:
  std::string _title;
  std::uint16_t _width, _height;
  std::unique_ptr<GLFWwindow, GLFWwindowDeleter> _window;

public:
  Window(std::string title, std::uint16_t width, std::uint16_t height,
         octo::Logger &logger);

  auto Handle() const -> GLFWwindow *;
};
} // namespace octo
