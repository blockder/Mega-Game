#pragma once
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"Player.h"
#include"Mesh.h"
#include"grid.h"
#include"Flag.h"



class World
{
public:
	std::vector<Player> playerlist;
	std::vector<Mesh> collisionMap;
	Grid chunks;
	Flag red;
	Flag blue;

	World() = default;
	World(float chunkSize);

	void loadMap(const char* modelfile, const char* transformFile);
	Player& getPlayer(int playerId);

	bool hitPlayer(int shooterId, glm::vec3 loc, glm::vec3 ray, int& playerId, float& distance);
	bool hitMap(glm::vec3 loc, glm::vec3 ray, float& hitDistance, int renderDistance);
	void sendFlags(Network::Server& server);
	void sendPlayerMovement(Network::Server& server);
private:
	glm::vec3 blueBase;
	glm::vec3 redBase;
	bool dropFlag(Flag& flag);
	bool stoleFlag(Flag& flag);
	bool score(Flag& flag);
};