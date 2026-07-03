#include"Player.h"

static int playerId = 0;

Player::Player()
{
	id = playerId;
	playerId++;
}