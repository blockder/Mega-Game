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
	Quaternion(glm::vec3 vector);

	Quaternion operator*(Quaternion other);


	glm::vec3 rotate(glm::vec3 vector);

	glm::mat4 getMatrix();
private:
	Quaternion inverse();
	void normalize();

};