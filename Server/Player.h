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
	std::string modelName;

	
	//properties
	float mass;

	//movment
	glm::vec3 velocity;
	glm::vec3 angularVelocity;


	Player(int client, Mesh hitbox, std::string modelName, float mass);
};