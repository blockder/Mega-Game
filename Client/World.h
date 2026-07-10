#pragma once
#include<vector>
#include"Grid.h"
class Hitbox;
class Model;
class RigidBody;
class Tank;

class World
{
public:
	std::vector<Model> map;
	std::vector<Model> collisionMap;
	std::vector<Tank> players;
	Tank* player;
	Grid chunks;


	World() = default;
	World(float chunkSize);

	Model getModel(std::string name);
	Tank& getPlayer(int playerId);

private:
	std::vector<Model> preloaded;
};