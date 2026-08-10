#pragma once
#include<vector>
#include"Grid.h"
#include <memory>
#include"Flag.h"
#include"Tank.h"
#include"Tab.h"

class Hitbox;
class Model;
class RigidBody;
class Gun;

class World
{
public:
	std::vector<Model> map;
	std::vector<Model> collisionMap;
	std::vector<Tank> players;
	int myId;
	Grid chunks;
	Flag red;
	Flag blue;
	Tab tab;


	World() = default;
	World(float chunkSize);
	void initialize();
	

	void loadMap(const char* collisionMap, const char* transform, const char* materials);
	Model getModel(std::string name);
	Tank& getPlayer(int playerId);
	TankBase getBase(std::string baseName);
	std::unique_ptr<Gun> getGun(std::string topname);
	void updateFlags();
	bool hitMap(glm::vec3 loc, glm::vec3 ray, glm::vec3& hit);

private:
	glm::vec3 redBase;
	glm::vec3 blueBase;
	std::vector<Model> preloaded;
	std::vector<TankBase> bases;
	std::vector<std::unique_ptr<Gun>> guns;
	void createTeamFlags();
};