#include "logger.h"
#include <memory>
#include <string>

#define GLFW_INCLUDE_NONE
#include "gl.hpp"
#include <GLFW/glfw3.h>

#include "mesh.h"
#include "shader.h"
#include "window.h"

int main() {
  {
    octo::Logger logger{std::make_unique<octo::TerminalSink>()};
    octo::Window window{"The Kraken", 800, 600, logger};

    auto mesh =
        octo::Mesh{{{0.0, 1.0, 0.0}, {-1.0, -1.0, 0.0}, {1.0, -1.0, 0.0}}};

    octo::Shader baseShader("./src/shader/fragmentShader.frag",
                            "./src/shader/vertexShader.vert", logger);

    /* Set background colour to BLACK */
    glClearColor(0.0, 0.0, 0.0, 1.0);

    /* Clear background with BLACK colour */
    glClear(GL_COLOR_BUFFER_BIT);

    while (!glfwWindowShouldClose(window.Handle())) {
      glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      mesh.Draw();

      glfwSwapBuffers(window.Handle());
      glfwPollEvents();
    }
  }

  glfwTerminate();
  return 0;
}
