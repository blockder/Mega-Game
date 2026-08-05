#pragma once
#include"Server.h"
#include"PlayerSlot.h"
#include"Session.h"

class Lobby
{
public:
	//lobby settings
	int TPS = 20;
	Network::Server* server;
	Session* session;

	Lobby(Network::Server& server, Session& session);

	void enter();
	void exit();
private:
	void gameTick();
	std::vector<Message> listen(int& client);

	//pre game state
	std::vector<PlayerSlot> playerPool;
	bool pregame;
	int getPlayer(int playerId);
	void pre_game(std::vector<Message> megaMessages, int client);

	//choosing teams
	bool chooseTeam;
	bool redPick;
	bool bluePick;
	std::vector<PlayerSlot> redTeam;
	std::vector<PlayerSlot> blueTeam;

	void chooseTeams(std::vector<Message> megaMessages, int client);
	void pickCaptains();
	void switchPick();

};