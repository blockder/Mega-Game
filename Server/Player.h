#pragma once
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"Mesh.h"
#include"Packets.h"

class Player
{
public:
	int id;
	int client;
	Mesh hitbox;
	Quaternion gunRotation;
	std::string baseName;
	std::string topName;
	Packet::Team team;


	
	//properties
	float mass;
	float health;

	//movment
	glm::vec3 velocity;
	glm::vec3 angularVelocity;


	Player(int client, Mesh hitbox, std::string baseName, std::string topName, float mass, Packet::Team team, float health);
};