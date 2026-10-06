#pragma once
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"Player.h"
#include"Mesh.h"
#include"grid.h"
#include"Flag.h"
#include"Landmine.h"
#include<unordered_map>


class World
{
public:
	//collesctions
	std::vector<Player> playerlist;
	std::vector<Mesh> collisionMap;
	std::vector<Landmine> landmines;

	Grid chunks;
	Flag red;
	Flag blue;

	World() = default;
	World(float chunkSize, Network::Server* server, int mapId);

	void loadMap();
	void loadMap(const char* modelfile, const char* transformFile);
	Player& getPlayer(int playerId);

	bool hitPlayer(int shooterId, glm::vec3 loc, glm::vec3 ray, int& playerId, float& distance);
	bool hitMap(glm::vec3 loc, glm::vec3 ray, float& hitDistance, int renderDistance);
	void sendFlags();
	void sendPlayerMovement();
	void updatePlayers();
	void updateLandmines();
	void damagePlayer(int shooterId, int playerId, float damage);
	void sendChatMessage(std::string message, std::string sender, glm::vec3 color);
private:
	Network::Server* server;
	static std::unordered_map<int, Packet::MapInfo> mapList;
	Packet::MapInfo mapInfo;
	Flag& getFlag(Packet::Team team);
	bool dropFlag(Flag& flag);
	bool stoleFlag(Flag& flag);
	bool score(Flag& flag);
};