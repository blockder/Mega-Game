#pragma once
#include<vector>
#include"Grid.h"
#include <memory>
#include"Flag.h"
#include"Tank.h"
#include"CubeMap.h"
#include"Sound.h"
#include<unordered_map>

class Hitbox;
class Model;
class RigidBody;
class Gun;
class Camera;

class World
{
public:
	//collections
	std::vector<Model> map;
	std::vector<Model> collisionMap;
	std::vector<Tank> players;
	std::unordered_map<int, Model> landmines;

	int myId;
	Grid chunks;
	Flag red;
	Flag blue;
	Sound killSound;



	World() = default;
	World(float chunkSize, float aspectRatio, int mapId);
	
	
	void drawMap(Shader& render3d, Shader& cubemap, Camera& camera);
	void drawFlags(Shader& effect3d,  Camera& camera);
	void loadMap(const char* collisionMap, const char* transform, const char* materials);
	void loadMap();
	Model getModel(std::string name);
	Tank& getPlayer(int playerId);
	Flag& getFlag(Packet::Team team);

	TankBase getBase(std::string baseName);
	std::unique_ptr<Gun> getGun(std::string topname);
	void updateFlags();
	bool hitMap(glm::vec3 loc, glm::vec3 ray, float maxDistance, glm::vec3& hit);
	bool scanMap(glm::vec3 loc, int chunkRadius, glm::vec3& hit, glm::vec3& normal);
	

	CubeMap skybox;
private:
	Packet::MapInfo mapInfo;
	static std::unordered_map<int, Packet::MapInfo> mapList;
	std::vector<Model> preloaded;
	std::vector<TankBase> bases;
	std::vector<std::unique_ptr<Gun>> guns;
	void createTeamFlags();
	void loadModels();
	void loadGuns(float yoffset, float aspectRatio);
	void loadBases(float yoffset);
	void addFlagBases();
};