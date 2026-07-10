#include"World.h"

Player& World::getPlayer(int playerId)
{
	for (Player& player : playerlist)
	{
		if (player.id == playerId)
			return player;
	}

	throw std::invalid_argument("invalid player id");
}