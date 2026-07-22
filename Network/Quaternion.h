#pragma once
#include<glm/glm.hpp>

class Quaternion
{
public:
	float w;
	float i;
	float j;
	float k;

	Quaternion();
	Quaternion(float w, float i, float j, float k);
	Quaternion(glm::vec3 axis, float rads);
	Quaternion(glm::vec3 startRot, glm::vec3 endRot);

	Quaternion operator*(Quaternion other);


	glm::vec3 rotate(glm::vec3 vector);

	glm::mat4 getMatrix();
	void normalize();
private:
	Quaternion inverse();
	

};