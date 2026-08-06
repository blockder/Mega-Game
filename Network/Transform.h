#pragma once
#include"Quaternion.h"

struct Transform
{
	glm::vec3 position;
	Quaternion rotation;
	Transform()
	{
		position = glm::vec3(0);
		rotation = Quaternion();
	}
	Transform(glm::vec3 position, Quaternion rotation)
		:position(position), rotation(rotation) {
	}
};