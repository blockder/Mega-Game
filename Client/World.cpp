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
	tab = Tab(this);
	myId = -1;

	//create team flags
	redBase = glm::vec3(10, 0, 0);
	blueBase = glm::vec3(-10, 0, 0);
	createTeamFlags();
	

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
	//std::cout << "couldn't find player" << std::endl;
	return players[0];
}

TankBase World::getBase(std::string baseName)
{
	for (TankBase& base : bases)
	{
		if (base.model.name == baseName)
		{
			TankBase newBase = base;
			newBase.model = Model(base.model);
			return newBase;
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
			std::unique_ptr<Gun> newGun = gun->clone();
			newGun->model = Model(gun->model);
			return newGun;
		}
	}

	std::cout << "gun not found" << std::endl;
	return nullptr;
}


void World::createTeamFlags()
{
	Hitbox flagHitbox(glm::vec3(0), 0.25, 1, 0.25, "Textures/blank.png");
	Square redModel(redBase, 0.5, 1, "Textures/red_flag.png");
	Square blueModel(blueBase, 0.5, 1, "Textures/blue_flag.png");
	red = Flag(flagHitbox, redModel, Packet::Team::red, redBase);
	blue = Flag(flagHitbox, blueModel, Packet::Team::blue, blueBase);
	red.hitbox.center = redBase;
	blue.hitbox.center = blueBase;
}

void World::updateFlags()
{
	if (red.stolen)
	{
		Tank& player = getPlayer(red.holder);
		glm::vec3 up = player.hitbox.rotation.rotate(glm::vec3(0, 1, 0));
		red.hitbox.center = player.hitbox.center + up * (player.hitbox.height + red.hitbox.height);
		red.model.center = red.hitbox.center;
	}
	if (blue.stolen)
	{
		Tank& player = getPlayer(blue.holder);
		glm::vec3 up = player.hitbox.rotation.rotate(glm::vec3(0, 1, 0));
		blue.hitbox.center = player.hitbox.center + up * (player.hitbox.height + blue.hitbox.height);
		blue.model.center = blue.hitbox.center;
	}
}