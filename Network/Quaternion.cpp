#include"Quaternion.h"
#include<iostream>

Quaternion::Quaternion()
{
	w = 1;
	i = 0;
	j = 0;
	k = 0;
}
Quaternion::Quaternion(float w, float i, float j, float k)
{
	this->w = w;
	this->i = i;
	this->j = j;
	this->k = k;
	
	
}

Quaternion::Quaternion(glm::vec3 axis, float rads)
{
	if(glm::length(axis) > 0)
		axis = glm::normalize(axis);
	rads /= 2.0f;
	w = glm::cos(rads);
	i = glm::sin(rads) * axis.x;
	j = glm::sin(rads) * axis.y;
	k = glm::sin(rads) * axis.z;

	normalize();
}
Quaternion::Quaternion(glm::vec3 startRot, glm::vec3 endRot)
{
	startRot = glm::normalize(startRot);
	endRot = glm::normalize(endRot);
	glm::vec3 rotationAxis = glm::cross(startRot, endRot);
	if (glm::length(rotationAxis) > 0.01)
		rotationAxis = glm::normalize(rotationAxis);
	float cosAngle = glm::clamp(glm::dot(startRot, endRot), -1.0f, 1.0f);
	float cos = glm::sqrt((1 + cosAngle)/2);
	float sin = glm::sqrt((1 - cosAngle)/2);

	w = cos;
	i = sin * rotationAxis.x;
	j = sin * rotationAxis.y;
	k = sin * rotationAxis.z;
	normalize();
	
}

Quaternion Quaternion::operator*(Quaternion q2)
{
	Quaternion product;
	Quaternion q1 = *this;
	product.w = q1.w * q2.w - q1.i * q2.i - q1.j * q2.j - q1.k * q2.k;
	product.i = q1.w * q2.i + q1.i * q2.w + q1.j * q2.k - q1.k * q2.j;
	product.j = q1.w * q2.j - q1.i * q2.k + q1.j * q2.w + q1.k * q2.i;
	product.k = q1.w * q2.k + q1.i * q2.j - q1.j * q2.i + q1.k * q2.w;

	//way 2
	/*glm::vec3 v1(q1.i, q1.j, q1.k);
	glm::vec3 v2(q2.i, q2.j, q2.k);
	glm::vec3 vnew = q1.w * v2 + q2.w * v1 + glm::cross(v1, v2);
	product.w = q1.w * q2.w - glm::dot(v1, v2);
	product.i = vnew.x;
	product.j = vnew.y;
	product.k = vnew.z;*/

	return product;
}

glm::vec3 Quaternion::rotate(glm::vec3 vector)
{
	Quaternion vecQ(0, vector.x, vector.y, vector.z);
	Quaternion result = *this * vecQ * inverse();
	return glm::vec3(result.i, result.j, result.k);
}
Quaternion Quaternion::inverse()
{
	Quaternion inverse;
	inverse.w = w;
	inverse.i = -i;
	inverse.j = -j;
	inverse.k = -k;
	float lenSQ = w * w + i * i + j * j + k * k;
	if (lenSQ > 0)
	{
		inverse.w /= lenSQ;
		inverse.i /= lenSQ;
		inverse.j /= lenSQ;
		inverse.k /= lenSQ;
	}
	return inverse;
}

void Quaternion::normalize()
{
	double length = std::sqrt(w * w + i * i + j * j + k * k);
	if (length == 0)
	{
		w = 1;
		i = 0;
		j = 0;
		k = 0;
		return;
	}
	w /= length;
	i /= length;
	j /= length;
	k /= length;
}



glm::mat4 Quaternion::getMatrix()
{
	glm::vec3 x = rotate(glm::vec3(1, 0, 0));
	glm::vec3 y = rotate(glm::vec3(0, 1, 0));
	glm::vec3 z = rotate(glm::vec3(0, 0, 1));

	return glm::mat4(glm::vec4(x, 0), glm::vec4(y, 0), glm::vec4(z, 0), glm::vec4(0, 0, 0, 1));
}