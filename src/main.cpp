#include "logger.h"
#include <fstream>
#include <iterator>
#include <memory>
#include <string>

#define GLFW_INCLUDE_NONE
#include "gl.hpp"
#include <GLFW/glfw3.h>

#include "mesh.h"
#include "window.h"

int main() {
  {
    octo::Logger logger{std::make_unique<octo::TerminalSink>()};
    octo::Window window{"The Kraken", 800, 600, logger};

    auto _mesh =
        octo::Mesh{{{0.0, 1.0, 0.0}, {-1.0, -1.0, 0.0}, {1.0, -1.0, 0.0}}};

    /* This is a handle to the shader program */
    GLuint shaderProgram;

    /* These are handles used to reference the shaders */
    GLuint vertexShader, fragmentShader;

    /*--------------------- Load Vertex and Fragment shaders from files and
     * compile them --------------------*/
    /* Read our shaders into the appropriate buffers */
    std::ifstream vertexSource("./src/shader/vertexShader.vert");
    std::ifstream fragmentSource("./src/shader/fragmentShader.frag");

    std::string vertexFile{std::istreambuf_iterator<char>(vertexSource),
                           std::istreambuf_iterator<char>()};
    std::string fragmentFile{std::istreambuf_iterator<char>(fragmentSource),
                             std::istreambuf_iterator<char>()};

    const GLchar *vSource = vertexFile.c_str();
    const GLchar *fSource = fragmentFile.c_str();

    /* Assign our handles a "name" to new shader objects */
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    /* Associate the source code buffers with each handle */
    glShaderSource(vertexShader, 1, &vSource, 0);
    glShaderSource(fragmentShader, 1, &fSource, 0);

    /* Free the temporary allocated memory */
    vertexSource.close();
    fragmentSource.close();

    /* Compile our shader objects */
    glCompileShader(vertexShader);
    glCompileShader(fragmentShader);
    /*-------------------------------------------------------------------------------------------------------*/

    /*-------------------- Create shader program, attach shaders to it and then
     * link it ---------------------*/
    /* Assign our program handle a "name" */
    shaderProgram = glCreateProgram();

    /* Attach our shaders to our program */
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    /* Bind attribute index 0 (shaderAttribute) to in_Position*/
    /* "in_Position" will represent "data" array's contents in the vertex shader
     */
    const unsigned int shaderAttribute = 0;
    glBindAttribLocation(shaderProgram, shaderAttribute, "in_Position");

    /* Link shader program*/
    glLinkProgram(shaderProgram);
    /*-------------------------------------------------------------------------------------------------------*/

    /* Set shader program as being actively used */
    glUseProgram(shaderProgram);

    /* Set background colour to BLACK */
    glClearColor(0.0, 0.0, 0.0, 1.0);

    /* Clear background with BLACK colour */
    glClear(GL_COLOR_BUFFER_BIT);

    while (!glfwWindowShouldClose(window.Handle())) {
      glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);

      _mesh.Draw();

      glfwSwapBuffers(window.Handle());
      glfwPollEvents();
    }
  }

  glfwTerminate();
  return 0;
}
