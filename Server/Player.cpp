#include"Player.h"

static int playerId = 1;

Player::Player(int client, glm::vec3 pos, Mesh baseHitbox, Mesh topHitbox, std::string name, std::string baseName, std::string topName, Packet::Team team
	, float health, glm::vec3 tankColor)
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
	this->tankColor = tankColor;
	velocity = glm::vec3(0);
	angularVelocity = glm::vec3(0);
	float extraHeight = 1.0f;
	damageHitbox = Mesh(baseHitbox.center + glm::vec3(0, topHitbox.scale.y + extraHeight, 0), baseHitbox.scale.x, baseHitbox.scale.y + topHitbox.scale.y + extraHeight,
		baseHitbox.scale.z);
	fireCooldown = Timer(20);
}

Message Player::sendPlayer()
{

	Message output("player");
	output.addSimple(id);
	output.add("new player");
	output.add(name);
	output.add(baseName);
	output.add(topName);
	output.addSimple(team);
	output.addSimple(health);
	output.addSimple(tankColor);

	return output;
}

void Player::sendCoins(Network::Server& server, int coins)
{
	Message getCoins("add coins");
	getCoins.addSimple(coins);
	server.addUpdate(getCoins, client, Network::ONE);
}
