#pragma once
#include"Server.h"
#include"PlayerSlot.h"

class Lobby
{
public:
	//lobby settings
	int TPS = 20;
	Network::Server* server;

	Lobby(Network::Server& server);

	void enter();
private:
	void gameTick();
	std::vector<Message> listen(int& client);

	//pre game state
	std::vector<PlayerSlot> playerPool;
	bool pregame;
	PlayerSlot& getPlayer(int playerId);
	void pre_game(std::vector<Message> megaMessages, int client);

};