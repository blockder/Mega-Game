#pragma once
#include<glm/glm.hpp>
#include<iostream>
#include"Quaternion.h"
#include<vector>

class Math
{
public:
	static void print(float parameter, const char* description);
	static void print(glm::vec3 vector, const char* description);
	static void print(Quaternion& quat, const char* description);

	static glm::vec3 planeIntersection(glm::vec3 planeP, glm::vec3 planeN, glm::vec3 p, glm::vec3 direction);
	static bool insideEdge(glm::vec3 l1, glm::vec3 l2, glm::vec3 p);
	static bool insideTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 p);
	static bool insideTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 l1, glm::vec3 l2, glm::vec3& inter);
	static float planeDistance(glm::vec3 planeP, glm::vec3 planeN, glm::vec3 point);
private:
	static glm::vec3 getNormal(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3);
};