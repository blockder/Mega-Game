#include<cmath>
#include "Camera.h"
#include"Tank.h"
#include "EngineMath.h"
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
	glm::vec2 mousePos = getMouse(window);

	//rotate up-down around local axis
	rotation = rotation * glm::mat3(glm::rotate(glm::mat4(1), mousePos.y, glm::vec3(1, 0, 0))) ;
	//rotate left-right 
	rotation = glm::mat3(glm::rotate(glm::mat4(1), -mousePos.x, glm::vec3(0, 1, 0))) * rotation;
	
	
	//reset the cursor
	resetMouse(window);
}
void Camera::move(Tank& player)
{
	if (!active)
		return;

	glm::vec3 up(0, 1, 0);
	glm::vec3 localFront = player.gun->model.rotation.rotate(glm::vec3(0, 0, 1));
	localFront -= up * glm::dot(localFront, up);
	localFront = glm::normalize(localFront);
	glm::vec3 right = glm::normalize(glm::cross(up, localFront));
	

	//update location
	glm::vec3 offset = glm::vec3(0, 1, 0) * 2.0f + localFront * 3.0f;
	location = player.physics.center + offset;

	//update direction
	glm::mat3 globalRot = glm::mat3(right, up, localFront);
	glm::mat3 localRot = glm::mat3(glm::rotate(glm::mat4(1), -0.8f, glm::vec3(1, 0, 0)));
	rotation = globalRot * localRot;


}
glm::vec2 Camera::getMouse(GLFWwindow* window)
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