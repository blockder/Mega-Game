#include "World.h"
#include"Hitbox.h"
#include"Model.h"
#include"RigidBody.h"
#include"Tank.h"
#include"TankBase.h"
#include"Gun.h"
#include"Pistol.h"


World::World(float chunkSize)
{
	collisionMap.reserve(100);
	chunks = Grid(chunkSize);

	//load models
	preloaded.push_back(Model("muzzle", "Models/muzzle_flash.obj", "Textures/muzzle_flash_texture.png"));
	preloaded.push_back(Model("turret1", "Models/turret1.obj", "Textures/blank.png"));
	preloaded.back().setColor(glm::vec3(0.0, 0.185, 0.0));
	preloaded.push_back(Model("base1", "Models/base1.obj", "Textures/blank.png"));
	preloaded.back().setColor(glm::vec3(0.0, 0.185, 0.0));
	
	//load bases
	bases.push_back(TankBase(getModel("base1"),glm::vec3(1,1,1), 10, 250, 2, 10));

	//load guns
	guns.push_back(std::make_unique<Pistol>(Pistol(getModel("turret1"), getModel("muzzle"), 2, 5, 20, 120)));
}

void World::loadMap(const char* collisionMapFile, const char* transform, const char* materials)
{
	//load collision map
	this->collisionMap = Model::loadModels(collisionMapFile, transform, materials);

	//load grid
	for (int i = 0; i < collisionMap.size(); i++)
	{
		Sphere boundingBox(collisionMap[i].center, collisionMap[i].getRadious());
		chunks.insert(boundingBox, i);
	}

	//load map
	this->map = collisionMap;

}
Model World::getModel(std::string name)
{
	for (Model& model : preloaded)
	{
		if (name == model.name)
			return model;
	}

	std::cout << "couldn't find model" << std::endl;
	return Model();
}

Tank& World::getPlayer(int playerId)
{
	for (Tank& player : players)
	{
		if (player.id == playerId)
			return player;
	}

	//if didn't find id return player
	return *player;
}

TankBase World::getBase(std::string baseName)
{
	for (TankBase& base : bases)
	{
		if (base.model.name == baseName)
		{
			return base;
		}
	}

	std::cout << "base not found" << std::endl;
	return TankBase();
}

std::unique_ptr<Gun> World::getGun(std::string topname)
{
	for (std::unique_ptr<Gun>& gun : guns)
	{
		if (gun->model.name == topname)
		{
			return gun->clone();
		}
	}

	std::cout << "gun not found" << std::endl;
	return nullptr;
}
