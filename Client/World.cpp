#include "World.h"
#include"Hitbox.h"
#include"Model.h"
#include"RigidBody.h"
#include"Tank.h"


World::World(float chunkSize)
{
	collisionMap.reserve(100);
	chunks = Grid(chunkSize);

	//load models
	preloaded.push_back(Model("tank", "Models/tankModel.obj", "Textures/blank.png"));
	preloaded.back().setColor(glm::vec3(0.0, 0.185, 0.0));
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