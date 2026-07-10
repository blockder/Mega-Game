#pragma once
#include<EngineMath.h>
#include"Quaternion.h"
#include"Vertex.h"

class Mesh
{
public:
	glm::vec3 center;
	Quaternion rotation;
	glm::vec3 scale;

	//mesh
	std::vector<Vertex> vertices;
	std::vector<glm::vec3> points;

	Mesh() = default;
	Mesh(glm::vec3 center, float width, float height, float depth);
private:
	void createHitBox(float width, float height, float depth);
};