#include "shader.h"

#include <fstream>
#include <iterator>

octo::Shader::Shader(std::string_view fragmentFile, std::string_view vertexFile,
                     octo::Logger &logger)
    : _fragmentFilePath(fragmentFile), _vertexFilePath(vertexFile),
      _logger(logger) {

  std::ifstream fragmentSource(_fragmentFilePath.data());
  if (!fragmentSource.is_open()) {
    logger.error("Could not open {}.", _fragmentFilePath.data());
  }
  std::ifstream vertexSource(_vertexFilePath.data());
  if (!vertexSource.is_open()) {
    logger.error("Could not open {}.", _fragmentFilePath.data());
  }

  std::string fragment{std::istreambuf_iterator<char>(fragmentSource),
                       std::istreambuf_iterator<char>()};
  std::string vertex{std::istreambuf_iterator<char>(vertexSource),
                     std::istreambuf_iterator<char>()};

  const GLchar *vSource = vertex.c_str();
  const GLchar *fSource = fragment.c_str();

  /* Assign our handles a "name" to new shader objects */
  _vertexShader = glCreateShader(GL_VERTEX_SHADER);
  _fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

  /* Associate the source code buffers with each handle */
  glShaderSource(_vertexShader, 1, &vSource, 0);
  glShaderSource(_fragmentShader, 1, &fSource, 0);

  /* Free the temporary allocated memory */
  vertexSource.close();
  fragmentSource.close();

  /* Compile our shader objects */
  glCompileShader(_vertexShader);
  glCompileShader(_fragmentShader);
  /*-------------------------------------------------------------------------------------------------------*/

  /*-------------------- Create shader program, attach shaders to it and then
   * link it ---------------------*/
  /* Assign our program handle a "name" */
  _shaderProgram = glCreateProgram();

  /* Attach our shaders to our program */
  glAttachShader(_shaderProgram, _vertexShader);
  glAttachShader(_shaderProgram, _fragmentShader);

  /* Bind attribute index 0 (shaderAttribute) to in_Position*/
  /* "in_Position" will represent "data" array's contents in the vertex shader
   */
  const unsigned int shaderAttribute = 0;
  glBindAttribLocation(_shaderProgram, shaderAttribute, "in_Position");

  /* Link shader program*/
  glLinkProgram(_shaderProgram);
  /*-------------------------------------------------------------------------------------------------------*/

  /* Set shader program as being actively used */
  glUseProgram(_shaderProgram);
}
