#include"Tank.h"
#include"Client.h"

Tank::Tank(Hitbox hitbox, Model model, float mass, int id, bool modifable)
{
	//movement
	this->hitbox = hitbox;
	physics = RigidBody(mass, &this->hitbox, modifable);

	//visual
	this->model = model;

	//properties
	this->id = id;
	health = 10;

}

void Tank::movement(GLFWwindow* window, float time)
{
	friction(window, time);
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
	
	//set model state
	model.center = hitbox.center;
	model.rotation = hitbox.rotation;

}

void Tank::sendTank(Network::Client& client)
{
	Packet::Hitbox hbPack(hitbox.center, hitbox.rotation, hitbox.width, hitbox.height, hitbox.depth);
	float mass = 0;
	if (physics.inverseMass != 0)
		mass = 1 / physics.inverseMass;

	//make message
	Message output("player");
	output.add("new player");
	output.addSimple(hbPack);
	output.add(model.name);
	output.addSimple(mass);
	client.addEvent(output, false);

}

void Tank::sendMovement(Network::Client& client)
{
	if (id == 0)
		return;
	Packet::BodyState bodyState(hitbox.center, hitbox.rotation, physics.velocity, physics.angularVelocity);

	Message output("player");
	output.addSimple(id);
	output.add("movement");
	output.addSimple(bodyState);
	client.addUpdate(output);
}

void Tank::friction(GLFWwindow* window, float time)
{
	glm::vec3 front = hitbox.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 side = hitbox.rotation.rotate(glm::vec3(1,0,0));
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
		physics.addTorque(up * pitch * 8.0f );
}

void Tank::interpolate(float jump)
{
	ts.interpolate(jump, hitbox.center, hitbox.rotation);
	model.center = hitbox.center;
	model.rotation = hitbox.rotation;

}