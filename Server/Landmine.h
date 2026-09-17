#pragma once
#include"Mesh.h"
#include"Packets.h"
#include"Server.h"

class World;

class Landmine
{
public:
	Mesh hitbox;
	int id;
	int playerId;
	Packet::Team team;
	float damage = 4;

	Landmine() = default;
	Landmine(glm::vec3 pos, int playerId, Packet::Team team);

	bool explode(Network::Server& server, World& world);

private:
	static int globalId;

};