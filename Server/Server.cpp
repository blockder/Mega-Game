#include"Server.h"
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include"Packets.h"
#include"Game.h"
#include"Lobby.h"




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
	Network::Server server = Network::Server("127.0.0.1", 5555, 1);

	//create game
	Game game(&server);

	//create lobby
	Lobby lobby(server);

	//loop
	//game.enter();
	lobby.enter();
}



