#include"World.h"

std::unordered_map<int, Packet::MapInfo> World::mapList = {
	{1, Packet::MapInfo("Models/map1.obj", "Models/transform_map1.json", "Models/map1.mtl", glm::vec3(0, 0, 120), glm::vec3(0, 0, -120))},
	{2, Packet::MapInfo("Models/map2.obj", "Models/transform_map2.json", "Models/map2.mtl", glm::vec3(28, 9.5, 75), glm::vec3(-28, 9.5, -75))},
	{3, Packet::MapInfo("Models/map2.gltf", "Models/map2.bin", "nothing", glm::vec3(28, 9.5, 75), glm::vec3(-28, 9.5, -75))},
	{4, Packet::MapInfo("Models/map1.gltf", "Models/map1.bin", "nothing", glm::vec3(0, 0, 120), glm::vec3(0, 0, -120))},
};

World::World(float chunkSize, Network::Server* server, int mapId)
{
	chunks = Grid(chunkSize);
	this->server = server;
	this->mapInfo = mapList[mapId];

	//create flags

	Mesh flagHitbox(glm::vec3(0), 0.25, 1, 0.25);
	red = Flag(flagHitbox, mapInfo.redBase + glm::vec3(0, flagHitbox.scale.y + 0.5, 0), Packet::Team::red);
	blue = Flag(flagHitbox, mapInfo.blueBase + glm::vec3(0, flagHitbox.scale.y + 0.5, 0), Packet::Team::blue);
	red.hitbox.center = red.base;
	blue.hitbox.center = blue.base;
}
Player& World::getPlayer(int playerId)
{
	for (Player& player : playerlist)
	{
		if (player.id == playerId)
			return player;
	}

	std::cout << "player doesn't exist" << std::endl;
	throw std::invalid_argument("invalid player id");
}

bool World::hitPlayer(int shooterId, glm::vec3 loc, glm::vec3 ray, int& playerId, float& minDistance)
{
	Player& shooter = getPlayer(shooterId);
	bool hitPlayer = false;
	int i = 0;
	//find first hit
	for (; i < playerlist.size(); i++)
	{
		Player& player = playerlist[i];
		if (player.id == shooterId || player.team == shooter.team || player.health == 0)
			continue;
		glm::vec3 hit;
		if (player.damageHitbox.touchRay(loc, ray, hit) )
		{
			minDistance = glm::distance(loc, hit);
			playerId = player.id;
			hitPlayer = true;
			break;
		}
	}

	//check for closer hits
	for (; i < playerlist.size(); i++)
	{
		Player& player = playerlist[i];
		if (player.id == shooterId || player.team == shooter.team || player.health == 0)
			continue;
		glm::vec3 hit;
		if (player.damageHitbox.touchRay(loc, ray, hit))
		{
			float distance = glm::distance(loc, hit);
			if (distance < minDistance)
			{
				minDistance = distance;
				playerId = player.id;
			}
		}
	}
	return hitPlayer;
}

bool World::hitMap(glm::vec3 loc, glm::vec3 ray, float& minDistance, int renderDistance)
{
	// get all chunks to be checked
	std::vector<glm::vec3> chunkList = Math::chunkLine(loc, ray, chunks.chunkSize, renderDistance);

	minDistance = renderDistance * chunks.chunkSize;
	bool hitMap = false;


	//for rach chunk
	for (int chunk = 0; chunk < chunkList.size(); chunk++)
	{
		std::vector<int> blocks = chunks.getData(chunkList[chunk]);

		//for each block in chunk
		for (int i = 0; i < blocks.size(); i++)
		{
			Mesh& block = collisionMap[blocks[i]];
			glm::vec3 possibleHit;
			if (block.touchRay(loc, ray, possibleHit))
			{
				float distance = glm::distance(loc, possibleHit);
				if (distance < minDistance)
				{
					minDistance = distance;
					hitMap = true;
				}
			}
		}
	}
	return hitMap;
}

void World::loadMap()
{
	loadMap(mapInfo.objName.c_str(), mapInfo.transformName.c_str());
}
void World::loadMap(const char* modelfile, const char* transformFile)
{
	//this->collisionMap = Mesh::loadMeshes(modelfile, transformFile);
	this->collisionMap = Mesh::load_glTF(modelfile, transformFile);

	//load grid
	for (int i = 0; i < collisionMap.size(); i++)
	{
		Sphere boundingBox(collisionMap[i].center, collisionMap[i].getRadious());
		chunks.insert(boundingBox, i);
	}
}
void::World::sendPlayerMovement()
{
	for (Player& player : playerlist)
	{
		Packet::BodyState bodyState(player.pos, player.baseHitbox.rotation, player.velocity, player.angularVelocity);

		Message output("player");
		output.addSimple(player.id);
		output.add("movement");
		output.addSimple(bodyState);
		output.addSimple(player.gunRotation);
		server->addUpdate(output, player.client, Network::ALL);
	}
}
void World::updatePlayers()
{
	for (Player& player : playerlist)
	{
		player.fireCooldown.step();
	}
}
void World::updateLandmines()
{
	for (int i = 0; i < landmines.size(); i++)
	{
		if (landmines[i].explode(*server, *this))
		{
			landmines.erase(landmines.begin() + i);
			i--;
		}
	}
}
void World::damagePlayer(int shooterId, int playerId, float damage)
{
	//update health
	Player& player = getPlayer(playerId);
	Player& shooter = getPlayer(shooterId);
	if (player.health == 0)
		return;
	player.health -= glm::min(player.health, damage);

	//kill
	if (player.health == 0)
	{
		//send kill
		Message output("player");
		output.addSimple(shooterId);
		output.add("add kill");
		server->addEvent(output, -1, Network::ALL, false);
		

		//if player was flag holder
		if (getFlag(shooter.team).stolen && playerId == getFlag(shooter.team).holder)
		{
			shooter.sendCoins(*server, 5);
		}

		//send kill message
		sendChatMessage(player.name + " was killed by " + shooter.name, "", glm::vec3(0));

	}

	//send health
	Message output("player");
	output.addSimple(playerId);
	output.add("health");
	output.addSimple(player.health);
	server->addEvent(output, -1, Network::ALL, false);

}

Flag& World::getFlag(Packet::Team team)
{
	if (team == Packet::Team::blue)
		return blue;
	return red;
}
void World::sendFlags()
{
	//steal red
	if (stoleFlag(red))
		red.sendFlag(*server);

	//steal blue
	if (stoleFlag(blue))
		blue.sendFlag(*server);

	// red
	if (dropFlag(red))
	{
		red.sendFlag(*server);
		blue.sendFlag(*server);
	}
	

	// blue
	if (dropFlag(blue))
	{
		blue.sendFlag(*server);
		red.sendFlag(*server);
	}
}

bool World::dropFlag(Flag& flag)
{
	if (!flag.stolen)
		return false;

	Player& holder = getPlayer(flag.holder);

	//check if player scored
	if (holder.health > 0)
	{
		return score(flag);
	}

	//drop flag
	float distance;
	if (hitMap(holder.pos , glm::vec3(0, -1, 0), distance, 10))
	{
		glm::vec3 dropPoint = holder.pos + glm::vec3(0, -1, 0) * (distance - flag.hitbox.scale.y);
		flag.hitbox.center = dropPoint;
	}
	else
	{
		flag.hitbox.center = flag.base;
	}
	flag.stolen = false;
	flag.holder = -1;


	return true;
}
bool World::stoleFlag(Flag& flag)
{
	if (flag.stolen)
		return false;

	for (Player& player : playerlist)
	{
		if (player.baseHitbox.inside(flag.hitbox))
		{
			if (player.health == 0)
				continue;

			if (player.team == flag.team)
			{
				flag.hitbox.center = flag.base;
			}
			else
			{
				flag.holder = player.id;
				flag.stolen = true;
				player.sendCoins(*server, 5);
			}
			return true; 
		}
	}
	return false;
}

bool World::score(Flag& flag)
{
	Player& holder = getPlayer(flag.holder);

	//holder flag
	Flag* holderFlag = &red;
	if (holder.team == Packet::Team::blue)
	{
		holderFlag = &blue;
	}
	

	if (glm::distance(holder.pos, holderFlag->base) < 2.0) 
	{
		holderFlag->teamScore++;
		flag.hitbox.center = flag.base;
		flag.stolen = false;
		flag.holder = -1;

		//send coins to holder
		holder.sendCoins(*server, 20);
	
		return true;
	}
	return false;

}
void World::sendChatMessage(std::string message, std::string sender, glm::vec3 color)
{
	Message output("chat");
	output.add(sender);
	output.addSimple(color);
	output.add(message);
	server->addUpdate(output, -1, Network::ALL);
}