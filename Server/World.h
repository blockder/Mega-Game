#pragma once
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"Player.h"
#include"Mesh.h"
#include"grid.h"

class World
{
public:
	std::vector<Player> playerlist;
	std::vector<Mesh> collisionMap;
	Grid chunks;

	World() = default;
	World(float chunkSize);

	void loadMap(const char* modelfile, const char* transformFile);
	Player& getPlayer(int playerId);

	bool hitPlayer(int shooterId, glm::vec3 loc, glm::vec3 ray, int& playerId, float& distance);
	bool hitMap(glm::vec3 loc, glm::vec3 ray, float& hitDistance, int renderDistance);
};