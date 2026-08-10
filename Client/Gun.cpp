#include"Gun.h"
#include"Client.h"


Gun::Gun(Collider colldier, Model gunModel, GunType type, float turnAngle)
{
	this->collider = colldier;
	this->model = gunModel;
	this->type = type;
	this->turnAngle = turnAngle;
	
}

void Gun::draw(Shader& render3d, Shader& effect3d, Shader& render2d, Camera& camera)
{
	model.draw(render3d, camera);
}

void Gun::movement(Tank& tank, GLFWwindow* window, float time, Camera& camera)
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

void Gun::sendBullet(Network::Client& client, int id, glm::vec3 loc, glm::vec3 ray, float damage)
{
	//send message
	Packet::Bullet bullet(id, loc, ray, damage);
	Message fire("bullet");
	fire.addSimple(bullet);
	client.addEvent(fire, false);
}

