#pragma once
#include<glm/glm.hpp>
#include"Timer.h"
#include<vector>
#include"Interpolator.h"


class Tank;
struct GLFWwindow;
class Interpolator;
class World;



class Camera
{
	friend class CubeMap;
public:
	glm::vec3 location;
	glm::mat3 rotation;
	bool active;
	
	//screen settings
	int screenWidth;
	int screenHeight;
	float aspectRatio;


	Camera() = default;
	Camera(int screenWidth, int screenHeight);

	glm::mat4 getMatrix();

	void setFOV(float FOV);
	void move(GLFWwindow* window);
	void move(Tank& player, World& world);
	void shake();


	void resetMouse(GLFWwindow* window);
	glm::vec3 rayCast(glm::vec2 mouse);
private:
	//camera properties
	float nearPlane = 0.1f;
	float farPlane = 100.0f;
	float FOV = 90.0f;
	float speed = 0.05f;

	//shake effect
	Timer shakeTimer;
	int stepI;
	unsigned int stepAmount = 15;
	std::vector<Interpolator> shakeSteps;
	void createSteps();

};