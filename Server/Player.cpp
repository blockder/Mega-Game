#include"Player.h"

static int playerId = 1;

Player::Player(int client, glm::vec3 pos, Mesh baseHitbox, Mesh topHitbox, std::string name, std::string baseName, std::string topName, Packet::Team team, float health)
{
	id = playerId;
	playerId++;
	this->client = client;
	this->pos = pos;
	this->baseHitbox = baseHitbox;
	this->topHitbox = topHitbox;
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

	Message output("player");
	output.addSimple(id);
	output.add("new player");
	output.add(name);
	output.addSimple(pos);
	output.add(baseName);
	output.add(topName);
	output.addSimple(team);
	output.addSimple(health);

	return output;
}