#pragma once
#include<glm/glm.hpp>
#include"Quaternion.h"

class TargetState
{
public:
	//t between 0 - 1
	float t;
	glm::vec3 endPos;
	glm::vec3 startPos;
	Quaternion startRot;
	Quaternion endRot;

	TargetState() = default;
	TargetState(glm::vec3 startPos, glm::vec3 endPos, Quaternion startRot, Quaternion endRot);
	void interpolate(float jump, glm::vec3& position, Quaternion& rotation);

};