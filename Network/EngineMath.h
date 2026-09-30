#pragma once
#include<cmath>
#include"Quaternion.h"
#include<glm/glm.hpp>
#include<vector>
#include<glfw/glfw3.h>

class Math
{
public:
	static void print(float parameter, const char* description);
	static void print(glm::vec2 vector, const char* description);
	static void print(glm::vec3 vector, const char* description);
	static void print(Quaternion& quat, const char* description);

	static glm::vec3 planeIntersection(glm::vec3 planeP, glm::vec3 planeN, glm::vec3 p, glm::vec3 direction);
	static bool insideEdge(glm::vec3 l1, glm::vec3 l2, glm::vec3 p);
	static bool insideTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 p);
	static bool interTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 loc, glm::vec3 direction, glm::vec3& inter);
	static bool insideTriangle(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3, glm::vec3 l1, glm::vec3 l2, glm::vec3& inter);
	static float planeDistance(glm::vec3 planeP, glm::vec3 planeN, glm::vec3 point);
	static std::vector<glm::vec3> chunkLine(glm::vec3 loc, glm::vec3 direction, float chunkSize, int amount);
	static std::vector<glm::vec3> chunkSphere(glm::vec3 loc, int chunkRadius, float chunkSize);
	static int roundDown(float num);
	static bool sphereIntersection(glm::vec3 center, float radious, glm::vec3 loc, glm::vec3 ray, glm::vec3& inter);
	static glm::vec2 getMouse(GLFWwindow* window, int screenWidth, int screenHeight);
	static glm::vec3 getNormal(glm::vec3 t1, glm::vec3 t2, glm::vec3 t3);
private:
	static std::vector<glm::vec3> generateChunkSquare(glm::vec3 middleChunk, int lengthX, int lengthY, int lengthZ);
};