#include"Server.h"
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"World.h"
#include"Player.h"


//network settings
Network::Server server;

//game settings
int TPS = 20;
World world;

void gameTick();
void listen();
void handleEvents(Message& events, int client);
void handleUpdates(Message& updates, int client);

int main()
{
	//initialize glfw
	glfwInit();
   //initialize winsock
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	//create server
	server = Network::Server("127.0.0.1", 5555, 1);

	//create world
	world = World();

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

void gameTick()
{
	listen();
	server.sendEvents(false);
}

void listen()
{
	Message megaMessage;
	int client;
	while (server.getRequest(megaMessage, client))
	{
		std::string type = megaMessage.read();
		if (type == "event")
		{
			handleEvents(megaMessage, client);
			continue;
		}
		if (type == "update")
		{
			handleUpdates(megaMessage, client);
			continue;
		}
		std::cout << "undefined message type :" << type << std::endl;
	}
}

void handleEvents(Message& events, int client)
{
	while (events.length > 0)
	{
		Message event = events.readMessage();
		int messageId = event.readSimple<int>();
		std::string header = event.read();
		std::cout << header << std::endl;
		Message n("hello");
		server.addEvent(n, client, Network::Target::ONE, false);
	}
}
void handleUpdates(Message& updates, int client)
{
	while (updates.length > 0)
	{
		Message update = updates.readMessage();
		std::string header = update.read();
	}
}