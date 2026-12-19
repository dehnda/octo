#include "logger.h"
#include <fstream>
#include <iterator>
#include <memory>
#include <string>

#define GLFW_INCLUDE_NONE
#include "gl.hpp"
#include <GLFW/glfw3.h>

#include "window.h"

int main() {
  {
    octo::Logger logger{std::make_unique<octo::TerminalSink>()};
    octo::Window window{"The Kraken", 800, 600, logger};

    /* Create a variable to hold the VAO identifier */
    GLuint vertexArrayObject;

    /* Create a variable to hold the VBO identifier */
    GLuint triangleVBO;

    /* This is a handle to the shader program */
    GLuint shaderProgram;

    /* These pointers will receive the contents of our shader source code files
     */
    // GLchar *vertexSource, *fragmentSource;

    /* These are handles used to reference the shaders */
    GLuint vertexShader, fragmentShader;

    const unsigned int shaderAttribute = 0;

    /* Vertices of a triangle (counter-clockwise winding) */
    float data[3][3] = {{0.0, 1.0, 0.0}, {-1.0, -1.0, 0.0}, {1.0, -1.0, 0.0}};

    /*---------------------- Initialise VBO - (Note: do only once, at start of
     * program) ---------------------*/
    /* Core profile requires a VAO to store the vertex attribute configuration
     */
    glGenVertexArrays(1, &vertexArrayObject);
    glBindVertexArray(vertexArrayObject);

    /* Create a new VBO and use the variable "triangleVBO" to store the VBO id
     */
    glGenBuffers(1, &triangleVBO);

    /* Make the new VBO active */
    glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);

    /* Upload vertex data to the video device */
    glBufferData(GL_ARRAY_BUFFER, sizeof(data), data, GL_STATIC_DRAW);

    /* Specify that our coordinate data is going into attribute index
     * 0(shaderAttribute), and contains three floats per vertex */
    glVertexAttribPointer(shaderAttribute, 3, GL_FLOAT, GL_FALSE, 0, 0);

    /* Enable attribute index 0(shaderAttribute) as being used */
    glEnableVertexAttribArray(shaderAttribute);

    /* Make the new VBO active. */
    glBindBuffer(GL_ARRAY_BUFFER, triangleVBO);
    /*-------------------------------------------------------------------------------------------------------*/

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

      /* Actually draw the triangle, giving the number of vertices provided by
       invoke glDrawArrays while telling that our data is a triangle and we want
       to draw 0-3 vertexes
    */
      glDrawArrays(GL_TRIANGLES, 0, (sizeof(data) / 3) / sizeof(GLfloat));
      /*---------------------------------------------------------------*/

      glfwSwapBuffers(window.Handle());
      glfwPollEvents();
    }
  }

  glfwTerminate();
  return 0;
}
