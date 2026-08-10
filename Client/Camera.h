#pragma once
#include<glm/glm.hpp>


class Tank;
struct GLFWwindow;


class Camera
{
	
public:
	glm::vec3 location;
	glm::mat3 rotation;
	bool active;
	
	Camera() = default;
	Camera(int screenWidth, int screenHeight);

	glm::mat4 getMatrix();

	void move(GLFWwindow* window);
	void move(Tank& player);

	glm::vec2 getMouse(GLFWwindow* window);
	void resetMouse(GLFWwindow* window);
	glm::vec3 rayCast(glm::vec2 mouse);
private:
	int screenWidth;
	int screenHeight;
	float aspectRatio;
	float nearPlane = 0.1f;
	float farPlane = 100.0f;
	float FOV = 90.0f;
	float speed = 0.05f;

};