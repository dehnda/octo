#pragma once

#include "gl.hpp"
#include "logger.h"

#include <string>

namespace octo {

class Shader {
private:
  std::string _fragmentFilePath, _vertexFilePath;

  octo::Logger &_logger;

  GLuint _shaderProgram;
  GLuint _vertexShader, _fragmentShader;

public:
  explicit Shader(std::string_view fragmentFile, std::string_view vertexFile,
                  octo::Logger &logger);
};

} // namespace octo
