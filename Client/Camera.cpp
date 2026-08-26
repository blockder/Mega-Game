#include<cmath>
#include "Camera.h"
#include"Tank.h"
#include "EngineMath.h"
#include"World.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/rotate_vector.hpp>
#include<glm/gtx/vector_angle.hpp>
#include<iostream>



Camera::Camera(int screenWidth, int screenHeight)
{
	location = glm::vec3(0);
	rotation = glm::mat3(1);
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	aspectRatio = (float)screenWidth / screenHeight;
	active = true;
	shakeTimer = Timer(45);
	shakeTimer.time = 0;
	createSteps();
}

glm::mat4 Camera::getMatrix()
{
	glm::mat4 cameraMovement = glm::translate(glm::mat4(1), location);
	glm::mat4 view = glm::inverse(cameraMovement * glm::mat4(rotation));
	glm::mat4 projection = glm::perspective(FOV, aspectRatio, nearPlane, farPlane);
	return projection * view;
}

void Camera::move(GLFWwindow* window)
{
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE || !active)
		return;
	
	//move
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		location += rotation[2] * -speed;
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		location += rotation[2] * speed;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		location += rotation[0] * -speed;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		location += rotation[0] * speed;
	}
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
	{
		location += glm::vec3(0, 1, 0) * speed;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
	{
		location += glm::vec3(0,1,0) * -speed;
	}

	//rotate
	glm::vec2 mousePos = Math::getMouse(window, screenWidth, screenHeight);

	//rotate up-down around local axis
	rotation = rotation * glm::mat3(glm::rotate(glm::mat4(1), mousePos.y, glm::vec3(1, 0, 0))) ;
	//rotate left-right 
	rotation = glm::mat3(glm::rotate(glm::mat4(1), -mousePos.x, glm::vec3(0, 1, 0))) * rotation;
	
	
	//reset the cursor
	resetMouse(window);
}
void Camera::move(Tank& player, World& world)
{
	if (!active)
		return;

	//get directions
	glm::vec3 up(0, 1, 0);
	glm::vec3 localFront = player.gun->model.rotation.rotate(glm::vec3(0, 0, 1));
	localFront -= up * glm::dot(localFront, up);
	localFront = glm::normalize(localFront);
	glm::vec3 right = glm::normalize(glm::cross(up, localFront));
	glm::vec3 center = player.base.collider.hitbox.center;
	

	//update location
	glm::vec3 offset = glm::vec3(0, 1, 0) * 2.5f + localFront * 4.0f;
	location = center + offset;

	//update direction
	glm::mat3 globalRot = glm::mat3(right, up, localFront);
	glm::mat3 localRot = glm::mat3(glm::rotate(glm::mat4(1), -0.8f, glm::vec3(1, 0, 0)));
	rotation = globalRot * localRot;

	//ray cast
	glm::vec3 hit;
	if (world.hitMap(center, glm::normalize(offset), hit))
	{
		if (glm::distance(hit, center) < glm::length(offset))
		{
			location = center + (hit - center) * 0.9f;
		}
	}
	if (shakeTimer.time > 0)
	{
		shake();
	}

}

void Camera::setFOV(float FOV)
{
	this->FOV = FOV;
}


void Camera::resetMouse(GLFWwindow* window)
{
	//reset the cursor
	glfwSetCursorPos(window, screenWidth / 2, screenHeight / 2);
}

glm::vec3 Camera::rayCast(glm::vec2 mouse)
{
	float fov = glm::tan(FOV / 2.0);
	float z = -1;
	float y = fov * mouse.y;
	float x = fov * aspectRatio * mouse.x;
	glm::vec3 ray(x, y, z);

	//normalize ray
	ray = glm::normalize(ray);

	//rotate to match camera  direction
	ray = rotation * ray;
	return ray;
}
void Camera::createSteps()
{
	shakeSteps.clear();
	stepI = 0;
	for(int i = 0; i< stepAmount; i++)
	{
		int x = std::rand() % 101 - 50;
		int y = std::rand() % 101 - 50;
		int z = std::rand() % 101 - 50;
		glm::vec3 endStep(x, y, z);
		endStep = glm::normalize(endStep);
		int length = std::rand() % 8 + 3;
		endStep *= 0.5 / length;
		glm::vec3 startStep = glm::vec3(0);
		if (i > 0)
			startStep = Interpolator::toVec(shakeSteps[i - 1].end);
		shakeSteps.push_back(Interpolator(startStep, endStep));
	}
}
void Camera::shake()
{
	if (shakeTimer.step())
	{
		location += Interpolator::toVec(shakeSteps[stepI].interpolate(float(stepAmount) / shakeTimer.duration));
		if (shakeSteps[stepI].t == 1)
		{
			shakeSteps[stepI].t = 0;
			stepI++;
		}
	}
	else
	{
		shakeTimer.reset();
		stepI = 0;
		createSteps();
	}
}