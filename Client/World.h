#pragma once
#include<vector>
#include"Grid.h"
#include <memory>

class Hitbox;
class Model;
class RigidBody;
class Tank;
class TankBase;
class Gun;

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

	void loadMap(const char* collisionMap, const char* transform, const char* materials);
	Model getModel(std::string name);
	Tank& getPlayer(int playerId);
	TankBase getBase(std::string baseName);
	std::unique_ptr<Gun> getGun(std::string topname);

private:
	std::vector<Model> preloaded;
	std::vector<TankBase> bases;
	std::vector<std::unique_ptr<Gun>> guns;
};