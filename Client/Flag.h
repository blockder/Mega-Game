#pragma once
#include"Hitbox.h"
#include"Square.h"
#include"Packets.h"


class Flag
{
public:
	Hitbox hitbox;
	Square model;
	glm::vec3 base;
	Packet::Team team;
	int teamScore;
	int holder;
	bool stolen;

	Flag() = default;
	Flag(Hitbox hitbox, Square model, Packet::Team team, glm::vec3 base);

	void draw(Shader& shaderProgram, Camera& camera);
};