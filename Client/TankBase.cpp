#include"TankBase.h"
#include"RigidBody.h"
#include"EngineMath.h"



TankBase::TankBase(Model baseModel, glm::vec3 size, float mass, float speed, float turnAngle, int maxHealth)
{
	this->model = baseModel;
	this->size = size;
	this->mass = mass;
	this->speed = speed;
	this->turnAngle = turnAngle;
	this->maxHealth = maxHealth;
	onGround = false;
	locked = false;
}

void TankBase::movement(GLFWwindow* window, float time, RigidBody& physics)
{
	if (!onGround || locked) return;
	onGround = false;
	Mesh& hitbox = *physics.geometry;
	friction(window, time, physics);
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		return;
	

	glm::vec3 front = hitbox.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = hitbox.rotation.rotate(glm::vec3(0, 1, 0));

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		physics.addForce(front * speed);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		physics.addForce(front * -speed);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		hitbox.rotation = Quaternion(up, turnAngle * time) * hitbox.rotation;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		hitbox.rotation = Quaternion(up, -turnAngle * time) * hitbox.rotation;
	}
}


void TankBase::friction(GLFWwindow* window, float time, RigidBody& physics)
{
	Mesh& hitbox = *physics.geometry;
	glm::vec3 front = hitbox.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 side = hitbox.rotation.rotate(glm::vec3(1, 0, 0));
	glm::vec3 up = hitbox.rotation.rotate(glm::vec3(0, 1, 0));

	//side friction
	float sideFriction = -glm::dot(side, physics.velocity) * 25.0f;
	if (std::abs(sideFriction) > 1.0f)
		physics.addForce(side * sideFriction);

	//front friction
	float frontFriction = -glm::dot(front, physics.velocity) * 35.0f;
	if (std::abs(frontFriction) > 1.0f)
		physics.addForce(front * frontFriction);

	//anti pitch
	float pitch = -glm::dot(up, physics.angularVelocity) * 7.0f;
	if (std::abs(pitch) > 0.1f)
		physics.addTorque(up * pitch * 40.0f);
}