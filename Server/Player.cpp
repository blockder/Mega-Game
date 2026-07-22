#include"Player.h"

static int playerId = 1;

Player::Player(int client, Mesh hitbox, std::string baseName, std::string topName, float mass, Packet::Team team, float health)
{
	id = playerId;
	playerId++;
	this->client = client;
	this->hitbox = hitbox;
	this->baseName = baseName;
	this->topName = topName;
	this->mass = mass;
	this->team = team;
	this->health = health;
	velocity = glm::vec3(0);
	angularVelocity = glm::vec3(0);
}