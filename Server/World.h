#pragma once
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"Player.h"

class World
{
public:
	std::vector<Player> playerlist;

	Player& getPlayer(int playerId);

};