#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include <iostream>
#include"Game.h"
#include"Lobby.h"
#include"Client.h"
#include"Session.h"
#include"Text.h"
#include"Input.h"
#include<openAL/al.h>
#include<openAL/alc.h>


//window settings
GLFWwindow* window;
int screenWidth = 800;
int screenHeight = 800;
const bool fullScreen = true;
const float masterVolume = 0.5;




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
	if (fullScreen)
	{
		glfwMaximizeWindow(window);
		glfwGetWindowSize(window, &screenWidth, &screenHeight);
	}
	
	glfwMakeContextCurrent(window);
	gladLoadGL();

	//initialize inputs
	glfwSetScrollCallback(window, Input::scroll_callback);
	Text::loadChars("Models/font.fnt");
	glfwSetKeyCallback(window, Input::key_callback);
	glfwSetCharCallback(window, Input::character_callback);
	srand(time(0));

	//initiate network
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	Network::Client client;

	//initialize openAL
	ALCdevice* device = alcOpenDevice(nullptr);
	if (!device)
	{
		ALCenum error = alcGetError(nullptr);

		std::cerr << "OpenAL device initialization failed."
			<< " Error code: 0x"
			<< std::hex << error << std::dec << '\n';

		const ALCchar* name =
			alcGetString(nullptr, ALC_DEFAULT_DEVICE_SPECIFIER);

		std::cerr << "Default device: "
			<< (name ? name : "(none)") << '\n';

	}

	//create context
	ALCcontext* context = alcCreateContext(device, NULL);
	if (!context)
		std::cout << "falied to create context" << std::endl;
	alcMakeContextCurrent(context);
	alDistanceModel(AL_INVERSE_DISTANCE);
	alListenerf(AL_GAIN, masterVolume);
	


	//connect to server
	client.Connect("gifts-originally.gl.at.ply.gg:9041", 1);
	//client.Connect("127.0.0.1:5555", 1);

	//create session
	Session session;
	session.mode = 1;
	session.user = Profile("allon", "base4", "sniperGun", glm::vec3(0.0, 0.185, 0.0));
	session.team = Packet::Team::red;
	session.mapId = 3;

	//create game
	Game game = Game(window, client, screenWidth, screenHeight, session);

	//create lobby
	Lobby lobby(window, client, screenWidth, screenHeight, session);

	if (session.mode == 0)
		lobby.enter(3);

	//loop
	while (!glfwWindowShouldClose(window))
	{
		if(session.mode == 0)
			lobby.enter(0);
		if(session.mode == 1)
			game.enter();
	}


	//close window, glfw, network, and openAL
	client.Disconnect();
	glfwDestroyWindow(window);
	glfwTerminate();
	WSACleanup();
	alcMakeContextCurrent(NULL);
	alcDestroyContext(context);
	alcCloseDevice(device);

	return 0;
}

