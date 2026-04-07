/*
Description:
	Contains the geometry vertex attributes for each shape.
Copyright (c):
	2021 Sharjeel Ali <sharjeelali@cmail.carleton.ca>
	2016 Doran Nussbaum <nussbaum@scs.carleton.ca>
*/
#ifndef GEOMETRY_H_
#define GEOMETRY_H_

#define GLEW_STATIC

#include <GL/glew.h>
#include <GL/freeglut.h>

#include <glm/glm.hpp>
#include <map>
#include <vector>
#include <string>

//define the Vertex struct containing position, color, and normal
struct Vertex {
	glm::vec3 pos_;
	glm::vec3 color_;
	glm::vec3 normal_;
};

//The geometry class contains the vertex attributes, the type
// and the name of the shape to create.
// Modern OpenGL: uses VAO/VBO instead of immediate mode.
class Geometry {

private:
	
	std::string name_;

	// Modern OpenGL handles
	GLuint vao_;
	GLuint vbo_;
	int numVertices_;

public:

	Geometry(std::string name);
	~Geometry();
	
	std::string GetName(void);

	// Build VAO/VBO from a flat array of Vertex data
	void BuildBuffers(const std::vector<Vertex>& vertices);

	// Render the geometry (just binds VAO and draws)
	void Render();

	int GetNumVertices() const { return numVertices_; }
};

#endif
