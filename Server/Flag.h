#pragma once
#include"Mesh.h"
#include"Packets.h"
#include"Server.h"


class Flag
{
public:
	Mesh hitbox;
	glm::vec3 base;
	Packet::Team team;
	int teamScore;
	int holder;
	bool stolen;

	Flag() = default;
	Flag(Mesh hitbox, glm::vec3 base, Packet::Team team);

	void sendFlag(Network::Server& server);
};