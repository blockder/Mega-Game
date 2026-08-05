#include"Tank.h"
#include"Client.h"
#include"Pistol.h"
#include"Camera.h"

Tank::Tank(std::string name, Hitbox hitbox, TankBase base, std::unique_ptr<Gun> gun, int id, bool modifable, Packet::Team team)
{
	//movement
	this->hitbox = hitbox;
	physics = RigidBody(base.mass, &this->hitbox, modifable);

	//visual
	this->base = base;
	this->gun = std::move(gun);
	deathAnimation = DeathAnimation(this, 40, 30, 50, 80, base.model.getColor());
	nameTag = Text(name, hitbox.center + glm::vec3(0,1,0), 0.2);
	nameTag.setColor(glm::vec3(1, 0, 0));
	if (team == Packet::Team::blue)
		nameTag.setColor(glm::vec3(0, 0, 1));

	//properties
	this->id = id;
	this->team = team;
	this->name = name;
	health = base.maxHealth;
	spacePress = false;


}

void Tank::draw(Shader& render3d, Shader& effect, Camera& camera)
{
	
	base.model.draw(render3d, camera);
	gun->draw(render3d, effect, camera);

}
void Tank::setCenter(glm::vec3 center)
{
	hitbox.center = center;
	base.model.center = center;
	gun->model.center = center;
	nameTag.setPos(center + hitbox.rotation.rotate(glm::vec3(0,1,0)) * 1.0f);
}
void Tank::setRotation(Quaternion rotation)
{
	hitbox.rotation = rotation;
	base.model.rotation = rotation;
	gun->model.rotation = rotation * gun->rotation;
}
void Tank::movement(GLFWwindow* window, float time)
{

	base.movement(window, time, physics);
	gun->movement(window, time);
	
	//set model state
	setCenter(hitbox.center);
	setRotation(hitbox.rotation);

	if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
	{
		health = 0;
	}
	
}

void Tank::sendTank(Network::Client& client)
{
	Packet::Hitbox hbPack(hitbox.center, hitbox.rotation, hitbox.width, hitbox.height, hitbox.depth);
	Packet::Model topModel(gun->model.center, gun->model.rotation);

	//make message
	Message output("player");
	output.add("new player");
	output.addSimple(hbPack);
	output.add(name);
	output.add(base.model.name);
	output.add(gun->model.name);
	output.addSimple(team);
	output.addSimple(health);
	client.addEvent(output, false);

}

void Tank::sendMovement(Network::Client& client)
{
	if (id == -1)
		return;
	Packet::BodyState bodyState(hitbox.center, hitbox.rotation, physics.velocity, physics.angularVelocity);
	
	Message output("player");
	output.addSimple(id);
	output.add("movement");
	output.addSimple(bodyState);
	output.addSimple(gun->model.rotation);
	client.addUpdate(output);
}



void Tank::interpolate(float step)
{
	if (tsPos.size == 0 || tsRot.size == 0 || tsTopRot.size == 0)
		return;

	//interpolate
	std::vector<float> newPos = tsPos.interpolate(step);
	std::vector<float> newRotation = tsRot.interpolate(step);
	std::vector<float> newTopRotation = tsTopRot.interpolate(step);

	//get position and rotations
	glm::vec3 pos(newPos[0], newPos[1], newPos[2]);
	Quaternion rotation(newRotation[0], newRotation[1], newRotation[2], newRotation[3]);
	Quaternion topRotation(newTopRotation[0], newTopRotation[1], newTopRotation[2], newTopRotation[3]);

	setCenter(pos);
	hitbox.rotation = rotation;
	base.model.rotation = rotation;
	gun->model.rotation = topRotation;

}

void Tank::fire(Network::Client& client, GLFWwindow* window)
{
	gun->fire(*this, client, window);
}

