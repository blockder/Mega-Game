#pragma once
#include"Shader.h"
#include"Vertex.h"
#include"Quaternion.h"
#include<glm/glm.hpp>
#include<vector>


namespace ParticalSystem
{
	class Emission;
}

class Mesh
{
	friend class ParticalSystem::Emission;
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
	glm::vec3 getNormal(int vertex);
	void setColor(glm::vec3 color);
	glm::vec3 getColor();
	void setUV(glm::vec2 scale, glm::vec2 offset);
	void setTexture(GLuint textureId);
	GLuint getTexture();
	static GLuint loadTexture(const char* file);
	void setOpacity(float opacity);
	float getRadious();
	bool touchRay(glm::vec3 loc, glm::vec3 ray, glm::vec3& hit);
	bool touchRay(glm::vec3 loc, float maxDistance, glm::vec3& hit, glm::vec3& normal);

protected:
	float opacity = 1;
	glm::vec3 color;
	void loadVBO();

private:
	//opengl
	GLuint VBO;
	GLuint VAO;
	GLuint Texture;
};