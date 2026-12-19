#include "window.h"

octo::Window::Window() : Window("The Kraken", 800, 600) {}

octo::Window::Window(std::string title, std::uint16_t width,
                     std::uint16_t height) {
  // create window
  if (!glfwInit()) {
    std::fprintf(stderr, "Failed to initialize GLFW\n");
    // throw exception probably?
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
  if (!window) {
    std::fprintf(stderr, "Failed to create GLFW window\n");
    glfwTerminate();
    // throw exception probably?
  }

  _window.reset(window);

  glfwMakeContextCurrent(_window.get());

  if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
    std::fprintf(stderr, "Failed to initialize GLAD\n");
    glfwTerminate();
    // throw exception probably?
  }

  glViewport(0, 0, width, height);
}

auto octo::Window::Handle() const -> GLFWwindow * { return _window.get(); }
