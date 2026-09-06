#pragma once
#include"Square.h"

class Bar
{
public:
	glm::vec2 center;
	float width;
	float height;
	Square square;
	float speed;
	float t;

	Bar() = default;
	Bar(glm::vec2 center, float width, float height, glm::vec3 color);
	
	void draw(Shader& shaderProgram, float aspectRatio);
	void setProgress(float t);
	void addProgress(float step);
	void progress();


};