#include "EngineMath.h"
#include<vector>
#include<iostream>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/rotate_vector.hpp>
#include<glm/gtx/vector_angle.hpp>

void Math::print(float parameter, const char* description)
{
	std::cout << description << ": " << parameter << std::endl;
}

void Math::print(glm::vec3 vector, const char* description)
{
	std::cout << description << ": " << vector.x << ", " << vector.y << ", " << vector.z << std::endl;
}

void Math::print(Quaternion& quat, const char* description)
{
	std::cout << description << ": " << quat.w << ", " << quat.i << ", " << quat.j << ", "<< quat.k << std::endl;
}

glm::vec3 Math::planeIntersection(glm::vec3 planeP, glm::vec3 planeN, glm::vec3 p, glm::vec3 direction)
{
	float t = glm::dot(planeN, planeP - p) / glm::dot(planeN, direction);
	return p + direction * t;
}

bool Math::insideEdge(glm::vec3 l1, glm::vec3 l2, glm::vec3 p)
{
	return glm::dot(p-l1, p-l2) < 0;
}

bool Math::insideTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 p)
{
	glm::vec3 normal = getNormal(t1, t2, t3);
	if (glm::dot(normal, glm::cross(p - t1, t2 - t1)) < 0)
		return false;
	if (glm::dot(normal, glm::cross(p - t2, t3 - t2)) < 0)
		return false;
	return glm::dot(normal, glm::cross(p - t3, t1 - t3)) >= 0;
}

bool Math::interTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 loc, glm::vec3 direction, glm::vec3& inter)
{
	glm::vec3 normal = getNormal(t1, t2, t3);
	if (glm::dot(normal, direction) == 0)
		return false;
	inter = planeIntersection(t1, normal, loc, direction);
	return insideTriangle(t1, t2, t3, inter);
}

bool Math::insideTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 l1, glm::vec3 l2, glm::vec3& inter)
{
	glm::vec3 planeN = getNormal(t1, t2, t3);
	glm::vec3 direction = l2 - l1;

	//check if intersects with plane
	if (glm::dot(planeN, direction) == 0)
		return false;

	//find intersection with plane
	glm::vec3 intersection = planeIntersection(t1, planeN, l1, direction);

	//check if intersection inside edge
	if (!insideEdge(l1, l2, intersection))
		return false;

	//check if intersection is inside triangle
	if (!insideTriangle(t1, t2, t3, intersection))
		return false;

	inter = intersection;
	return true;
}

float Math::planeDistance(glm::vec3 planeP, glm::vec3 planeN, glm::vec3 point)
{
	return glm::dot(planeN, point - planeP);
}


glm::vec3 Math::getNormal(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3)
{
	return glm::normalize(glm::cross(t2 -t1, t1 - t3));
}

std::vector<glm::vec3> Math::chunkLine(glm::vec3 loc, glm::vec3 direction, float chunkSize, int amount)
{
	std::vector<glm::vec3> chunkList;
	glm::vec3 n;

	//find first chunk
	n.x = roundUp(loc.x / chunkSize);
	n.y = roundUp(loc.y / chunkSize);
	n.z = roundUp(loc.z / chunkSize);
	chunkList.push_back(n);
	amount--;

	//find more chunks
	int xStep = direction.x > 0 ? 1 : -1;
	int yStep = direction.y > 0 ? 1 : -1;
	int zStep = direction.z > 0 ? 1 : -1;
	while (amount > 0)
	{
		//find t
		float tx, ty, tz;
		if (direction.x != 0) tx = ((n.x + xStep) * chunkSize - loc.x) / direction.x;
		else tx = 2 * chunkSize;
		if (direction.y != 0) ty = ((n.y + yStep) * chunkSize - loc.y) / direction.y;
		else ty = 2 * chunkSize;
		if (direction.z != 0) tz = ((n.z + zStep) * chunkSize - loc.z) / direction.z;
		else tz = 2 * chunkSize;

		//find minimun t
		if (tx < ty)
		{
			if (tx < tz)
				n.x += xStep;
			
			else
				n.z += zStep;
		}
		else
		{
			if (ty < tz)
				n.y += yStep;
	
			else
				n.z += zStep;
		}

		//check if n is zero
		if (n.x == 0) n.x += xStep;
		if (n.y == 0) n.y += yStep;
		if (n.z == 0) n.z += zStep;

		//update n
		chunkList.push_back(n);
		amount--;
	}
	return chunkList;
}

int Math::roundUp(float num)
{
	if (num > 0)
		return (int)(num + 1);
	return (int)(num - 1);
}