#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include <iostream>
#include"Game.h"
#include"Lobby.h"
#include"MouseScroll.h"
#include"Client.h"

//window settings
GLFWwindow* window;
int screenWidth = 800;
int screenHeight = 800;




int main()
{
	//initialize glfw
	glfwInit();
	//specify the version of opengl
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//tel opengl we are using only core profile
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//create a glfwWindow with size and name
	window = glfwCreateWindow(screenWidth, screenHeight, "openGl", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "falied to create window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	gladLoadGL();
	glfwSetScrollCallback(window, MouseScroll::scroll_callback);

	//initiate network
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	Network::Client client;

	//connect to server
	//client.Connect("gifts-originally.gl.at.ply.gg:9041", 1);
	client.Connect("127.0.0.1:5555", 1);

	//create game
	Game game = Game(window, client, screenWidth, screenHeight);

	//create lobby
	Lobby lobby(window, client, screenWidth, screenHeight);

	//loop
	//game.enter();
	lobby.enter();


	//close window, glfw, network
	glfwDestroyWindow(window);
	glfwTerminate();
	WSACleanup();
	return 0;
}

