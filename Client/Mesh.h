#pragma once
#include"Shader.h"
#include"Vertex.h"
#include"quaternion.h"
#include<glm/glm.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<vector>

class Mesh
{
public:
	//state
	glm::vec3 center;
	Quaternion rotation;
	
	//model
	std::vector<Vertex> vertices;
	std::vector<glm::vec3> points;

	Mesh() = default;
	Mesh(const char* texture);
	glm::vec3 worldSpace(glm::vec3 point);

protected:
	void loadVBO();
	virtual void draw(Shader& shaderProgram);

private:
	//opengl
	GLuint VBO;
	GLuint VAO;
	GLuint Texture;
	void createTexture(const char* file);
};