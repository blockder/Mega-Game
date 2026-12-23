#include"Server.h"
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include"Packets.h"
#include"Game.h"
#include"Lobby.h"
#include"Session.h"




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

	srand(time(0));

	//create server
	Network::Server server = Network::Server("127.0.0.1", 5555, 1);

	//create Session
	Session session;
	session.mode = 0;
	session.mapId = 3;

	//create game
	Game game(&server, session);

	//create lobby
	Lobby lobby(server, session);

	//loop
	while (true)
	{
		if(session.mode == 0)
			lobby.enter();
		if (session.mode == 1)
		{
			game.enter();
			std::cout << "game server" << std::endl;
		}

	}
}





