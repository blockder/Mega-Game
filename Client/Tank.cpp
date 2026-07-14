#include"Tank.h"
#include"Client.h"

Tank::Tank(Hitbox hitbox, TankBase base, std::unique_ptr<Gun> gun, float mass, int id, bool modifable)
{
	//movement
	this->hitbox = hitbox;
	physics = RigidBody(mass, &this->hitbox, modifable);

	//visual
	this->base = base;
	this->gun = std::move(gun);

	//properties
	this->id = id;
	health = base.maxHealth;
	spacePress = false;

}

void Tank::movement(GLFWwindow* window, float time)
{
	base.movement(window, time, physics);
	gun->movement(window, time);
	
	//set model state
	base.model.center = hitbox.center;
	base.model.rotation = hitbox.rotation;
	gun->model.center = hitbox.center;
	gun->model.rotation = hitbox.rotation * gun->getRotation();

}

void Tank::sendTank(Network::Client& client)
{
	Packet::Hitbox hbPack(hitbox.center, hitbox.rotation, hitbox.width, hitbox.height, hitbox.depth);
	Packet::Model topModel(gun->model.center, gun->model.rotation);

	//make message
	Message output("player");
	output.add("new player");
	output.addSimple(hbPack);
	output.add(base.model.name);
	output.add(gun->model.name);
	output.addSimple(base.mass);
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
	output.addSimple(gun->model.rotation);
	client.addUpdate(output);
}



void Tank::interpolate(float jump)
{
	//interpolate hitbox
	ts.interpolate(jump, hitbox.center, hitbox.rotation);
	base.model.center = hitbox.center;
	base.model.rotation = hitbox.rotation;

	//interpolate top model
	glm::vec3 em;
	tstop.interpolate(jump, em, gun->model.rotation);
	gun->model.center = hitbox.center;

}

void Tank::fire(Network::Client& client, GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
		spacePress = false;
	if (!spacePress && glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
	{
		spacePress = true;
		Packet::Bullet bullet(id, hitbox.center, gun->model.rotation.rotate(glm::vec3(0, 0, -1)), 2);
		Message fire("bullet");
		fire.addSimple(bullet);
		client.addEvent(fire, false);

	}
}