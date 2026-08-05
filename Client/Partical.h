#pragma once
#include"Square.h"

class Partical
{
public:
	glm::vec3 pos;
	Square square;

	Partical() = default;
	Partical(glm::vec3 center, float width, float height, const char* texture);

	void draw(Shader& shaderProgram, Camera& camera);
	void setPos(glm::vec3 pos);

};