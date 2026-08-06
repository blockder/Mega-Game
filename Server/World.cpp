#include"World.h"

World::World(float chunkSize)
{
	chunks = Grid(chunkSize);

	//create flags
	redBase = glm::vec3(10, 0, 0);
	blueBase = glm::vec3(-10, 0, 0);
	Mesh flagHitbox(glm::vec3(0), 0.25, 1, 0.25);
	red = Flag(flagHitbox, redBase, Packet::Team::red);
	blue = Flag(flagHitbox, blueBase, Packet::Team::blue);
	red.hitbox.center = redBase;
	blue.hitbox.center = blueBase;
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
	bool hitPlayer = false;
	int i = 0;
	//find first hit
	for (; i < playerlist.size(); i++)
	{
		Player& player = playerlist[i];
		if (player.id == shooterId)
			continue;
		glm::vec3 hit;
		if (player.baseHitbox.touchRay(loc, ray, hit) || player.topHitbox.touchRay(loc, ray, hit))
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
		if (player.baseHitbox.touchRay(loc, ray, hit) || player.topHitbox.touchRay(loc, ray, hit))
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
		std::vector<int> blocks = chunks.getData(chunkCoordinate);
		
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
void::World::sendPlayerMovement(Network::Server& server)
{
	for (Player& player : playerlist)
	{
		Packet::BodyState bodyState(player.pos, player.baseHitbox.rotation, player.velocity, player.angularVelocity);

		Message output("player");
		output.addSimple(player.id);
		output.add("movement");
		output.addSimple(bodyState);
		output.addSimple(player.gunRotation);
		server.addUpdate(output, player.client, Network::ALL);
	}
}
void World::sendFlags(Network::Server& server)
{
	//steal red
	if (stoleFlag(red))
		red.sendFlag(server);

	//steal blue
	if (stoleFlag(blue))
		blue.sendFlag(server);

	// red
	if (dropFlag(red))
	{
		red.sendFlag(server);
		blue.sendFlag(server);
	}
	

	// blue
	if (dropFlag(blue))
	{
		blue.sendFlag(server);
		red.sendFlag(server);
	}
}

bool World::dropFlag(Flag& flag)
{
	if (!flag.stolen)
		return false;

	Player& holder = getPlayer(flag.holder);

	//player alive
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
		return true;
	}
	return false;

}