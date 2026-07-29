#include "EngineMath.h"
#include<GLFW/glfw3.h>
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

void Math::print(glm::vec2 vector, const char* description)
{
	std::cout << description << ": " << vector.x << ", " << vector.y << ", " << std::endl;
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
	n.x = roundDown(loc.x / chunkSize);
	n.y = roundDown(loc.y / chunkSize);
	n.z = roundDown(loc.z / chunkSize);
	chunkList.push_back(n);
	amount--;

	//find more chunks
	glm::vec3 chunkOffset(0);
	int xStep = 1, yStep = 1, zStep = 1;
	if (direction.x < 0)
	{
		xStep = -1;
		chunkOffset.x = -1;
		n.x++;
	}
	if (direction.y < 0)
	{
		yStep = -1;
		chunkOffset.y = -1;
		n.y++;
	}
	if (direction.z < 0)
	{
		zStep = -1;
		chunkOffset.z = -1;
		n.z++;
	}
	
	float maxStep = 3 * chunkSize;
	while (amount > 0)
	{
		//find t
		float tx = maxStep, ty = maxStep, tz = maxStep;
		if (direction.x != 0)	tx = ((n.x + xStep) * chunkSize - loc.x) / direction.x;
		if (direction.y != 0)	ty = ((n.y + yStep) * chunkSize - loc.y) / direction.y;
		if (direction.z != 0)	tz = ((n.z + zStep) * chunkSize - loc.z) / direction.z;
		
		//find minimun t
		float minT;
		if (tx < ty)
		{
			if (tx < tz)
			{
				n.x += xStep;
				minT = tx;
			}
			else
			{
				n.z += zStep;
				minT = tz;
			}
		}
		else
		{
			if (ty < tz)
			{
				n.y += yStep;
				minT = ty;
			}
			else
			{
				n.z += zStep;
				minT = tz;
			}
		}
		//update loc
		loc += direction * minT;

		//add chunk
		chunkList.push_back(n + chunkOffset);
		amount--;
	}
	return chunkList;
}

int Math::roundDown(float num)
{
	int round = int(num);
	if (round == num)
		return round;

	if (num >= 0)
		return round;
	return round - 1;
}

bool Math::sphereIntersection(glm::vec3 center, float radious, glm::vec3 loc, glm::vec3 ray, glm::vec3& inter)
{
	glm::vec3 m = loc - center;
	glm::vec3 v = glm::normalize(ray);

	//compute delta
	float delta = glm::pow(glm::dot(v, m), 2) + glm::pow(radious, 2) - glm::pow(glm::length(m), 2);

	if (delta < 0)
		return false;

	//find t
	float t1 = -glm::dot(v, m) + glm::sqrt(delta);
	float t2 = -glm::dot(v, m) - glm::sqrt(delta);
	
	//find closest intersection to loc
	float t = glm::min(t1, t2);

	if (t < 0)
		return false;

	inter = loc + v * t;
	return true;
}
glm::vec2 Math::getMouse(GLFWwindow* window, int screenWidth, int screenHeight)
{
	double mouseX, mouseY;
	glfwGetCursorPos(window, &mouseX, &mouseY);

	//step 1 normalize
	mouseX /= screenWidth;
	mouseY /= screenHeight;

	//step 2 multiply
	mouseX *= 2;
	mouseY *= -2;

	//step 3 move
	mouseX -= 1;
	mouseY += 1;

	return glm::vec2(mouseX, mouseY);
}