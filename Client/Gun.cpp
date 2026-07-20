#include"Gun.h"
#include"Client.h"


Gun::Gun(Model gunModel, GunType type, float turnAngle)
{
	this->model = gunModel;
	this->type = type;
	this->turnAngle = turnAngle;
	
}

void Gun::draw(Shader& shaderProgram, Shader& effect, Camera& camera)
{
	model.draw(shaderProgram, camera);
}

void Gun::movement(GLFWwindow* window, float time)
{
	glm::vec3 localUp(0, 1, 0);
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
	{
		rotation = Quaternion(localUp, turnAngle * time) * rotation;
	}
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
	{
		rotation = Quaternion(localUp, -turnAngle * time) * rotation;
	}
}

Quaternion Gun::getRotation()
{
	return rotation;
}