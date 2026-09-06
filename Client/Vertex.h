#pragma once
#include<glm/glm.hpp>

class Vertex
{
public:
	glm::vec3 pos;
	glm::vec3 normal;
	glm::vec2 texCoord;

	Vertex(glm::vec3 pos, glm::vec3 normal, glm::vec2 texCoord)
	{
		this->pos = pos;
		this->normal = normal;
		this->texCoord = texCoord;
	}
};