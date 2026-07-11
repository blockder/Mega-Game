#pragma once
#include"Mesh.h"

class Square : public Mesh
{
public:
	float width;
	float height;
	Square() = default;
	Square(glm::vec2 center, float width, float height, const char* texture);

	void draw(Shader& shaderProgram);
private:
	void createSquare();
};