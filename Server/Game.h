#pragma once
#include"Server.h"
#include"World.h"

class Game
{
public:
	//game settings
	int TPS = 20;
	World world;

	//network
	Network::Server* server;

	Game(Network::Server* server);

	void enter();
private:
	void gameTick();
	void listen();
	void handleEvents(Message& events, int client);
	void handleUpdates(Message& updates, int client);
};