#pragma once
#include"Shader.h"
#include"Vertex.h"
#include"quaternion.h"
#include<glm/glm.hpp>
#include<vector>



class Mesh
{
public:
	//state
	glm::vec3 center;
	Quaternion rotation;
	glm::vec3 scale;
	
	//model
	std::vector<Vertex> vertices;
	std::vector<glm::vec3> points;

	Mesh() = default;
	Mesh(const char* texture);
	glm::vec3 worldSpace(glm::vec3 point);
	void setColor(glm::vec3 color);
	glm::vec3 getColor();
	void setTexture(GLuint textureId);
	void setOpacity(float opacity);
	float getRadious();

protected:
	float opacity = 1;
	void loadVBO();
	void setTexture(const char* file);
	virtual void draw(Shader& shaderProgram);

private:
	//opengl
	GLuint VBO;
	GLuint VAO;
	GLuint Texture;
};