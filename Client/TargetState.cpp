#include "TargetState.h"

TargetState::TargetState(glm::vec3 startPos, glm::vec3 endPos, Quaternion startRot, Quaternion endRot)
{
	t = 0;
	this->startPos = startPos;
	this->endPos = endPos;
	this->startRot = startRot;
	this->endRot = endRot;
}

void TargetState::interpolate(float jump, glm::vec3& position, Quaternion& rotation)
{
	if (t == 1)
		return;
	t += jump;
	if (t > 1)
		t = 1;
	//set position
	position.x = endPos.x * t + startPos.x * (1 - t);
	position.y = endPos.y * t + startPos.y * (1 - t);
	position.z = endPos.z * t + startPos.z * (1 - t);
	
	//set rotation
	rotation.w = endRot.w * t + startRot.w * (1 - t);
	rotation.i = endRot.i * t + startRot.i * (1 - t);
	rotation.j = endRot.j * t + startRot.j * (1 - t);
	rotation.k = endRot.k * t + startRot.k * (1 - t);
	return;
}
