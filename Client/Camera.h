#pragma once
#include<glm/glm.hpp>
#include<GLFW/glfw3.h>


class Camera
{
public:
	glm::vec3 location;
	glm::mat3 rotation;

	Camera(int screenWidth, int screenHeight);

	glm::mat4 getMatrix();

	void move(GLFWwindow* window);

	glm::vec2 getMouse(GLFWwindow* window);
private:
	int screenWidth;
	int screenHeight;
	float aspectRatio;
	float nearPlane = 0.1f;
	float farPlane = 100.0f;
	float FOV = 90.0f;
	float speed = 0.05f;

};