#include"Tank.h"
#include"Client.h"
#include"Pistol.h"
#include"Lazer.h"
#include"Camera.h"
#include"Sniper.h"
#include<memory>


Tank::Tank(std::string name, glm::vec3 center, TankBase base, std::unique_ptr<Gun> gun, int id, bool modifable, Packet::Team team)
{
	//properties
	this->id = id;
	this->team = team;
	this->name = name;
	health = base.maxHealth;
	spacePress = false;

	//visual
	render = true;
	this->base = base;
	this->gun = std::move(gun);
	deathAnimation = DeathAnimation(this, 40, 30, 50, 80, base.model.getColor());
	nameTag = Text(name, physics.center + glm::vec3(0,1,0), 0.2);
	nameTag.setColor(glm::vec3(1, 0, 0));
	if (team == Packet::Team::blue)
		nameTag.setColor(glm::vec3(0, 0, 1));

	//physics
	std::vector<Collider*> colliders = { &Tank::base.collider, &Tank::gun->collider };
	physics = RigidBody(center, base.mass, colliders, modifable);


}

void Tank::draw(Shader& render3d, Shader& effect, Shader& render2d, Camera& camera)
{
	if (render)
	{
		base.model.draw(render3d, camera);
		gun->draw(render3d, effect, render2d, camera);
		//base.collider.hitbox.draw(render3d, camera);
		//gun->collider.hitbox.draw(render3d, camera);
	}
	if (gun->type == GunType::sniper)
	{
		Sniper* sniper = static_cast<Sniper*>(gun.get());
		if (sniper->aimMode)
		{
			gun->draw(render3d, effect, render2d, camera);

		}
	}

}
void Tank::setCenter(glm::vec3 center)
{
	physics.center = center;
	base.collider.hitbox.center = center + physics.rotation.rotate(base.collider.transform.position);
	gun->collider.hitbox.center = center + physics.rotation.rotate(gun->collider.transform.position);
	glm::vec3 modelCenter = base.collider.hitbox.center + physics.rotation.rotate(glm::vec3(0, 1, 0) * base.collider.hitbox.height);
	base.model.center = modelCenter;
	gun->model.center = modelCenter;
	nameTag.setPos(center + physics.rotation.rotate(glm::vec3(0,1,0)) * 1.0f);
}
void Tank::setRotation(Quaternion rotation)
{
	physics.rotation = rotation;
	base.collider.hitbox.rotation = rotation * base.collider.transform.rotation;
	gun->collider.hitbox.rotation = rotation * gun->collider.transform.rotation;
	base.model.rotation = rotation;
	gun->model.rotation = rotation * gun->rotation;
}
void Tank::movement(GLFWwindow* window, float time, Camera& camera)
{
	
	base.movement(window, time, physics);
	gun->movement(*this, window, time, camera);
	
	//set model state
	setCenter(physics.center);
	setRotation(physics.rotation);

	if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
	{
		health = 0;
	}
	
}

void Tank::sendTank(Network::Client& client)
{
	Hitbox& baseHitbox = base.collider.hitbox;
	Hitbox& topHitbox = gun->collider.hitbox;
	Packet::Hitbox baseHB(baseHitbox.center, baseHitbox.rotation, baseHitbox.width, baseHitbox.height, baseHitbox.depth);
	Packet::Hitbox topHB(topHitbox.center, topHitbox.rotation, topHitbox.width, topHitbox.height, topHitbox.depth);
	

	//make message
	Message output("player");
	output.add("new player");
	output.addSimple(baseHB);
	output.addSimple(topHB);
	output.add(name);
	output.addSimple(physics.center);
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
	Packet::BodyState bodyState(physics.center, physics.rotation, physics.velocity, physics.angularVelocity);
	
	Message output("player");
	output.addSimple(id);
	output.add("movement");
	output.addSimple(bodyState);
	output.addSimple(gun->model.rotation);
	output.addSimple(gun->collider.hitbox.center);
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
	setRotation(rotation);
	gun->model.rotation = topRotation;

}

void Tank::fire(Network::Client& client, GLFWwindow* window, World& world)
{
	gun->fire(*this, client, window);

}

