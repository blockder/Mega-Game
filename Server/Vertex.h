#pragma once
#include<vector>
#include<glm/glm.hpp>

class Vertex
{
public:
	glm::vec3 pos;
	glm::vec3 normal;
	Vertex(glm::vec3 position, glm::vec3 normal)
	{
		this->pos = position;
		this->normal = normal;
	}

};