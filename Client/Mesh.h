#pragma once
#include"Shader.h"
#include"Vertex.h"
#include"Quaternion.h"
#include<glm/glm.hpp>
#include<vector>



class Mesh
{
	friend class Text;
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
	Mesh(GLuint texture);
	virtual void draw(Shader& shaderProgram);
	glm::vec3 worldSpace(glm::vec3 point);
	void setColor(glm::vec3 color);
	glm::vec3 getColor();
	void setTexture(GLuint textureId);
	void setOpacity(float opacity);
	float getRadious();
	bool touchRay(glm::vec3 loc, glm::vec3 ray, glm::vec3& hit);

protected:
	float opacity = 1;
	void loadVBO();
	static GLuint loadTexture(const char* file);

private:
	//opengl
	GLuint VBO;
	GLuint VAO;
	GLuint Texture;
};