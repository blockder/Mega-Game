#include"Player.h"

static int playerId = 1;

Player::Player(int client, Mesh hitbox, std::string name, std::string baseName, std::string topName, Packet::Team team, float health)
{
	id = playerId;
	playerId++;
	this->client = client;
	this->hitbox = hitbox;
	this->name = name;
	this->baseName = baseName;
	this->topName = topName;
	this->team = team;
	this->health = health;
	velocity = glm::vec3(0);
	angularVelocity = glm::vec3(0);
}

Message Player::sendPlayer()
{
	Packet::Hitbox hitboxP(hitbox.center, hitbox.rotation, hitbox.scale.x, hitbox.scale.y, hitbox.scale.z);

	Message output("player");
	output.addSimple(id);
	output.add("new player");
	output.addSimple(hitboxP);
	output.add(name);
	output.add(baseName);
	output.add(topName);
	output.addSimple(team);
	output.addSimple(health);

	return output;
}