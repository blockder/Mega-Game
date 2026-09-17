#include"Landmine.h"
#include"World.h"

int Landmine::globalId = 0;

Landmine::Landmine(glm::vec3 pos, int playerId, Packet::Team team)
{
	this->hitbox = Mesh(pos, 0.5, 0.5, 0.5);
	this->id = globalId;
	globalId++;
	this->playerId = playerId;
	this->team = team;
}

bool Landmine::explode(Network::Server& server, World& world)
{
	//check if player touches 
	bool explode = false;
	int otherPlayerId = -1;
	for (Player& otherPlayer : world.playerlist)
	{
		if (otherPlayer.team != team && hitbox.inside(otherPlayer.damageHitbox))
		{
			explode = true;
			otherPlayerId = otherPlayer.id;
			break;
		}
	}
	
	if (explode)
	{
		//send explode message
		Message output("explode landmine");
		output.addSimple(id);
		output.addSimple(otherPlayerId);
		server.addUpdate(output, -1, Network::ALL);

		//do damage
		world.damagePlayer(playerId, otherPlayerId, damage);
		
	}

	return explode;

}
