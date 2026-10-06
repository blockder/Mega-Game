#pragma once
#include<glm/glm.hpp>
#include<string>

struct TransformMesh
{
	std::string name;
	glm::vec3 position;
	glm::vec3 scale;
	glm::vec4 rotation;
};

struct Material
{
	std::string name;
	std::string textureName;
	unsigned int textureId;
};