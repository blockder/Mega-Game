#include"World.h"

World::World(float chunkSize)
{
	chunks = Grid(chunkSize);
}
Player& World::getPlayer(int playerId)
{
	for (Player& player : playerlist)
	{
		if (player.id == playerId)
			return player;
	}

	throw std::invalid_argument("invalid player id");
}

bool World::hitPlayer(int shooterId, glm::vec3 loc, glm::vec3 ray, int& playerId, float& minDistance)
{
	bool hitPlayer = false;
	int i = 0;
	//find first hit
	for (; i < playerlist.size(); i++)
	{
		Player& player = playerlist[i];
		if (player.id == shooterId)
			continue;
		glm::vec3 hit;
		if (player.hitbox.touchRay(loc, ray, hit))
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
		if (player.id == shooterId)
			continue;
		glm::vec3 hit;
		if (player.hitbox.touchRay(loc, ray, hit))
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
	//get all chunks to be checked
	std::vector<glm::vec3> chunkList = Math::chunkLine(loc, ray, chunks.chunkSize, renderDistance);

	bool hitMap = false;
	int chunkNum = 0;
	int i = 0;

	//find first hit
	for (; chunkNum < chunkList.size(); chunkNum++)
	{
		glm::vec3& chunkCoordinate = chunkList[chunkNum];
		std::vector<int> blocks = chunks.getData(chunkCoordinate.x, chunkCoordinate.y, chunkCoordinate.z);
		for (; i < blocks.size(); i++)
		{
			Mesh& block = collisionMap[blocks[i]];
			glm::vec3 hit;
			if (block.touchRay(loc, ray, hit))
			{
				minDistance = glm::distance(loc, hit);
				hitMap = true;
				break;
			}
		}
		if (hitMap)
			break;
		i = 0;
	}
	

	//check for closer hits
	for (; chunkNum < chunkList.size(); chunkNum++)
	{
		glm::vec3& chunkCoordinate = chunkList[chunkNum];
		std::vector<int> blocks = chunks.getData(chunkCoordinate.x, chunkCoordinate.y, chunkCoordinate.z);
		
		for (; i < blocks.size(); i++)
		{
			Mesh& block = collisionMap[blocks[i]];
			glm::vec3 hit;
			if (block.touchRay(loc, ray, hit))
			{
				float distance = glm::distance(loc, hit);
				if (distance < minDistance)
				{
					minDistance = distance;
				}
			}
		}
		i = 0;
	}
	return hitMap;
}

void World::loadMap(const char* modelfile, const char* transformFile)
{
	this->collisionMap = Mesh::loadMeshes(modelfile, transformFile);

	//load grid
	for (int i = 0; i < collisionMap.size(); i++)
	{
		Sphere boundingBox(collisionMap[i].center, collisionMap[i].getRadious());
		chunks.insert(boundingBox, i);
	}
}