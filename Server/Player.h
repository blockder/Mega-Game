#pragma once
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"Mesh.h"
#include"Packets.h"
#include"Server.h"
#include"Timer.h"

class Player
{
public:
	int id;
	int client;
	glm::vec3 pos;
	Mesh baseHitbox;
	Mesh topHitbox;
	Mesh damageHitbox;
	std::string name;
	Quaternion gunRotation;
	std::string baseName;
	std::string topName;
	glm::vec3 tankColor;
	Packet::Team team;
	Timer fireCooldown;

	
	//properties
	float health;

	//movment
	glm::vec3 velocity;
	glm::vec3 angularVelocity;


	Player(int client, glm::vec3 pos, Mesh baseHitbox, Mesh topHitbox, std::string name, std::string baseName, std::string topName, Packet::Team team
		, float health, glm::vec3 tankColor);

	Message sendPlayer();
	void sendCoins(Network::Server& server, int coins);
};