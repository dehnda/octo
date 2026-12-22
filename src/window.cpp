#include "window.h"
#include "gl.hpp"

octo::Window::Window(std::string title, std::uint16_t width,
                     std::uint16_t height, octo::Logger &logger)
    : _title(title), _width(width), _height(height) {
  // create window
  if (!glfwInit()) {
    logger.error("Failed to initialize GLFW");
    // throw exception probably?
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(_width, _height, _title.c_str(), nullptr, nullptr);
  if (!window) {
    logger.error("Failed to create GLFW window");
    glfwTerminate();
    // throw exception probably?
  }

  _window.reset(window);

  glfwMakeContextCurrent(_window.get());

  if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
    logger.error("Failed to initialize GLAD");
    glfwTerminate();
    // throw exception probably?
  }

  glViewport(0, 0, width, height);
}

auto octo::Window::Handle() const -> GLFWwindow * { return _window.get(); }
