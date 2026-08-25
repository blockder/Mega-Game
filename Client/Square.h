#pragma once
#include"Mesh.h"

class Camera;

class Square : public Mesh
{
public:
	float width;
	float height;
	Square() = default;
	Square(glm::vec3 center, float width, float height, const char* texture);
	Square(glm::vec3 center, float width, float height, GLuint texture);

	void draw(Shader& shaderProgram, float aspectRatio);
	void draw(Shader& shaderProgram, Camera& camera);
	bool inside(glm::vec2 point);
	void setScale(float width, float height);
private:
	void createSquare();
};