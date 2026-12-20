#pragma once

#include "gl.hpp"
#include <vector>

namespace octo {

struct Vec3 {
  float x, y, z;
};

struct Vertex {
  Vec3 position;
  // Vec3 normal
  // Vec2 uv
};

class Mesh {
public:
  Mesh(std::vector<Vertex> vertices);

  auto Draw() -> void;

private:
  GLuint _vao;
  GLuint _vbo;
  std::vector<Vertex> _vertices;
};
} // namespace octo
