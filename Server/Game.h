#pragma once
#include"Server.h"
#include"World.h"
#include"Session.h"

class Game
{
public:
	//game settings
	int TPS = 20;
	World world;
	Session* session;

	//network
	Network::Server* server;

	Game(Network::Server* server, Session& session);

	void enter();
	void exit();
private:
	void gameTick();
	void listen();
	void handleEvents(Message& events, int client);
	void handleUpdates(Message& updates, int client);
	void finishGame();

};