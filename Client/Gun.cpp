#include"Gun.h"
#include"Client.h"
#include"World.h"


Gun::Gun(Collider colldier, Model gunModel, GunType type, float turnAngle)
{
	this->collider = colldier;
	this->model = gunModel;
	this->type = type;
	this->turnAngle = turnAngle;
	
}

void Gun::draw(Shader& render3d, Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{
	model.draw(render3d, camera);
}

void Gun::movement(Tank& tank, GLFWwindow* window, float time, Camera& camera)
{
	glm::vec3 localUp(0, 1, 0);
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
	{
		rotation = Quaternion(localUp, turnAngle * time) * rotation;
	}
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
	{
		rotation = Quaternion(localUp, -turnAngle * time) * rotation;
	}
}

void Gun::updateCenter(Tank& tank)
{
	model.center = tank.base.collider.hitbox.center + tank.physics.rotation.rotate(glm::vec3(0, 1, 0) * tank.base.collider.hitbox.height);
}

void Gun::updateRotation(Tank& tank)
{
	model.rotation = tank.physics.rotation * rotation;
}



void Gun::sendBullet(Network::Client& client, int id, glm::vec3 loc, glm::vec3 ray, float damage)
{
	//send message
	Packet::Bullet bullet(id, loc, ray, damage);
	Message fire("bullet");
	fire.addSimple(bullet);
	client.addEvent(fire, false);
}

void Gun::markPlayers(World& world, bool readyToFire)
{
	Packet::Team myTeam = world.getPlayer(world.myId).team;
	glm::vec3 ray = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 loc = collider.hitbox.center;
	for (Tank& player : world.players)
	{
		if (player.id == world.myId)
			continue;
		glm::vec3 hit;
		if (player.team != myTeam && player.health > 0 && readyToFire && player.damageHitbox.touchRay(loc, ray, hit) )
		{
			player.glow = true;
		}
		else
			player.glow = false;

	}
}



