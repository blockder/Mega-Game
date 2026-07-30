#include"Lobby.h"
#include<GLFW/glfw3.h>

Lobby::Lobby(Network::Server& server)
{
	this->server = &server;
}

void Lobby::enter()
{
	//reset lobby
	pregame = true;
	playerPool.clear();

	//game loop
	double currentTime = 0, prevTick = 0;
	while (true)
	{
		currentTime = glfwGetTime();
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick();
		}
	}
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

	server->sendEvents(false);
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
			if (header == "new player pool")
			{
				//add new player
				PlayerSlot player;
				playerPool.push_back(player);

				//send new player it's id
				Message newPlayerId("set id");
				newPlayerId.addSimple(player.id);
				server->addEvent(newPlayerId, client, Network::ONE, false);

				//send everyone new player
				Message newPlayerPool("add player pool");
				newPlayerPool.addSimple(player.id);
				server->addEvent(newPlayerPool, client, Network::ALL, false);

				//send new player all the other players
				for (int i = 0; i < playerPool.size() - 1; i++)
				{
					Message output("add player pool");
					output.addSimple(playerPool[i].id);
					server->addEvent(output, client, Network::ONE, false);
				}

			}
			if (header == "ready")
			{
				int playerId = event.readSimple<int>();
				getPlayer(playerId).ready = true;
			}
		}
	}

	//check if every player is ready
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
	}
}
PlayerSlot& Lobby::getPlayer(int playerId)
{
	for (int i = 0; i < playerPool.size(); i++)
	{
		if (playerPool[i].id == playerId)
			return playerPool[i];
	}
	std::cout << "couldn't find player slot : " << playerId << std::endl;
	PlayerSlot e;
	return e;
}

