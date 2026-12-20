#include "mesh.h"

octo::Mesh::Mesh(std::vector<Vertex> vertices) : _vertices(vertices) {

  /*---------------------- Initialise VBO - (Note: do only once, at start of
   * program) ---------------------*/
  /* Core profile requires a VAO to store the vertex attribute configuration
   */
  glGenVertexArrays(1, &_vao);
  glBindVertexArray(_vao);

  /* Create a new VBO and use the variable "triangleVBO" to store the VBO id
   */
  glGenBuffers(1, &_vbo);

  /* Make the new VBO active */
  glBindBuffer(GL_ARRAY_BUFFER, _vbo);

  /* Upload vertex data to the video device */
  glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * _vertices.size(),
               _vertices.data(), GL_STATIC_DRAW);

  const unsigned int shaderAttribute = 0;
  /* Specify that our coordinate data is going into attribute index
   * 0(shaderAttribute), and contains three floats per vertex */
  glVertexAttribPointer(shaderAttribute, 3, GL_FLOAT, GL_FALSE, 0, 0);

  /* Enable attribute index 0(shaderAttribute) as being used */
  glEnableVertexAttribArray(shaderAttribute);

  /* Make the new VBO active. */
  glBindBuffer(GL_ARRAY_BUFFER, _vbo);
}

auto octo::Mesh::Draw() -> void {
  /* Actually draw the triangle, giving the number of vertices provided by
   invoke glDrawArrays while telling that our data is a triangle and we want
   to draw 0-3 vertexes
*/
  glDrawArrays(GL_TRIANGLES, 0,
               ((sizeof(Vertex) * _vertices.size()) / 3) / sizeof(GLfloat));
  /*---------------------------------------------------------------*/
}
