#include"Lobby.h"
#include<GLFW/glfw3.h>

Lobby::Lobby(Network::Server& server, Session& session)
{
	this->server = &server;
	this->session = &session;
}

void Lobby::enter()
{
	//reset lobby
	pregame = true;
	chooseTeam = false;
	redPick = false;
	bluePick = false;
	playerPool.clear();
	blueTeam.clear();
	redTeam.clear();

	//game loop
	double currentTime = 0, prevTick = 0;
	while (session->mode == 0)
	{
		currentTime = glfwGetTime();
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick();
		}
	}
	return;
}

void Lobby::gameTick()
{
	int client;
	std::vector<Message> megaMessages = listen(client);

	//pre game state
	if (pregame)
	{
		pre_game(megaMessages, client);
	}

	//choose teams state
	if (chooseTeam)
	{
		chooseTeams(megaMessages, client);
	}

	server->sendEvents(false);
	server->sendPinnedMessages();
}
std::vector<Message> Lobby::listen(int& client)
{
	std::vector<Message> megaMessages;
	Message megaMessage;
	while (server->getRequest(megaMessage, client))
	{
		std::string type = megaMessage.read();
		if (type == "event")
		{
			megaMessages.push_back(megaMessage);
			continue;
		}
		if (type == "update")
		{
			continue;
		}
		std::cout << "undefined message type :" << type << std::endl;
	}
	return megaMessages;
}

void Lobby::pre_game(std::vector<Message> megaMessages, int client)
{
	//handle messages
	for (Message& events : megaMessages)
	{
		while (events.length > 0)
		{
			Message event = events.readMessage();
			int messageId = event.readSimple<int>();

			std::string header = event.read();
			if (header == "ACK")
			{
				int ackId = event.readSimple<int>();
				server->unPinMessage(ackId, client);
			}
			if (header == "new player pool")
			{
				std::string playername = event.read();
				std::cout << playername << " has joined the lobby" << std::endl;

				//add new player
				PlayerSlot player(client, playername);
				playerPool.push_back(player);

				//send new player it's id
				Message newPlayerId("my id");
				newPlayerId.addSimple(player.id);
				server->addEvent(newPlayerId, client, Network::ONE, false);

				//send everyone new player
				Message newPlayerPool("add player pool");
				newPlayerPool.addSimple(player.id);
				newPlayerPool.add(player.name);
				server->addEvent(newPlayerPool, -1, Network::ALL, true);

				//send new player all the other players
				for (int i = 0; i < playerPool.size() - 1; i++)
				{
					Message output("add player pool");
					output.addSimple(playerPool[i].id);
					output.add(playerPool[i].name);
					server->addEvent(output, client, Network::ONE, false);
				}

			}
			if (header == "ready")
			{
				int playerId = event.readSimple<int>();
				playerPool[getPlayer(playerId)].ready = true;
			}
			if (header == "disconnect")
			{
				int playerId = event.readSimple<int>();
				playerPool.erase(playerPool.begin() + getPlayer(playerId));
				Message disconnect("disconnect");
				disconnect.addSimple(playerId);
				server->addEvent(disconnect, client, Network::ALL, false);
			}
		}
	}

	//check if every player is ready
	if (playerPool.size() == 0)
		return;

	bool everyoneReady = true;
	for (PlayerSlot& player : playerPool)
	{
		if (!player.ready)
		{
			everyoneReady = false;
			break;
		}
	}
	if (everyoneReady)
	{
		pregame = false;
		chooseTeam = true;
		bluePick = true;
	}
}
int Lobby::getPlayer(int playerId)
{
	for (int i = 0; i < playerPool.size(); i++)
	{
		if (playerPool[i].id == playerId)
			return i;
	}
	std::cout << "couldn't find player slot : " << playerId << std::endl;
	
	return -1;
}
void Lobby::chooseTeams(std::vector<Message> megaMessages, int client)
{
	pickCaptains();

	//handle messages
	for (Message& events : megaMessages)
	{
		while (events.length > 0)
		{
			Message event = events.readMessage();
			int messageId = event.readSimple<int>();

			std::string header = event.read();
			if (header == "select player")
			{
				//read msg
				int playerId = event.readSimple<int>();
				int playerI = getPlayer(playerId);

				//add player to team
				Packet::Team team = Packet::Team::red;
				if (bluePick)
				{
					blueTeam.push_back(playerPool[playerI]);
					team = Packet::Team::blue;
				}
				else if (redPick)
				{
					redTeam.push_back(playerPool[playerI]);

				}

				playerPool.erase(playerPool.begin() + playerI);

				//send add team msg to everyone
				Message addTeam("add team");
				addTeam.addSimple(playerId);
				addTeam.addSimple(team);
				server->addEvent(addTeam, -1, Network::ALL, false);

				if(playerPool.size() > 0)
					switchPick();
			}
		}
	}

	//finish picking teams and start game
	if(playerPool.size() == 0 && blueTeam.size() + redTeam.size() > 0)
	{
		chooseTeam = false;
		int mapId = 3;
		std::cout << "start game" << std::endl;
		Message startGame("start game");
		startGame.addSimple(mapId);
		server->addEvent(startGame, -1, Network::ALL, false);
		session->mapId = mapId;
		exit();
	}
}

void Lobby::pickCaptains()
{
	if (blueTeam.empty() && bluePick && !playerPool.empty())
	{
		//blue captain
		PlayerSlot blueCaptain = playerPool[0];
		Message addTeamB("add team");
		addTeamB.addSimple(blueCaptain.id);
		addTeamB.addSimple(Packet::Team::blue);
		server->addEvent(addTeamB, -1, Network::ALL, false);
		blueTeam.push_back(blueCaptain);
		playerPool.erase(playerPool.begin());

		Message pick("choose player");
		server->addEvent(pick, blueCaptain.client, Network::ONE, false);
	}
	else if (redTeam.empty() && (redPick && !playerPool.empty() || playerPool.size() == 1))
	{
		//red captain
		PlayerSlot redCaptain = playerPool[0];
		Message addTeamR("add team");
		addTeamR.addSimple(redCaptain.id);
		addTeamR.addSimple(Packet::Team::red);
		server->addEvent(addTeamR, -1, Network::ALL, false);
		redTeam.push_back(redCaptain);
		playerPool.erase(playerPool.begin());

		Message pick("choose player");
		server->addEvent(pick, redCaptain.client, Network::ONE, false);
	}
}

void Lobby::switchPick()
{
	//new pick
	Message pick("choose player");
	if (bluePick)
	{
		bluePick = false;
		redPick = true;
		if(!redTeam.empty())
			server->addEvent(pick, redTeam.back().client, Network::ONE, false);
	}
	else if (redPick)
	{
		redPick = false;
		bluePick = true;
		if (!blueTeam.empty())
			server->addEvent(pick, blueTeam.back().client, Network::ONE, false);
	}
}
void Lobby::exit()
{
	session->mode = 1;
}

