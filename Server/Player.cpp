#include"Player.h"

static int playerId = 1;

Player::Player(int client, Mesh hitbox, std::string modelName, float mass)
{
	id = playerId;
	playerId++;
	this->client = client;
	this->hitbox = hitbox;
	this->modelName = modelName;
	this->mass = mass;
	velocity = glm::vec3(0);
	angularVelocity = glm::vec3(0);
}