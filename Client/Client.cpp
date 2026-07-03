#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include <iostream>
#include<glm/glm.hpp>
#include"Client.h"
#include"Mesh.h"
#include"Hitbox.h"
#include"Camera.h"
#include"RigidBody.h"
#include"Math.h"
#include"Collision.h"
#include"World.h"
#include"Tank.h"
#include"Model.h"
#include"Grid.h"


//window settings
GLFWwindow* window;
int screenWidth = 800;
int screenHeight = 800;

//network settings
Network::Client client;

//game settings
int FPS = 60;
int TPS = 20;
float chunkSize = 1.0f;
Camera camera(screenWidth, screenHeight);
World world;



//functions
void gameTick(float time);
void frameTick(float time, RigidBody& emp);
void draw(Shader& shaderProgram);
void listen();
void handleEvents(Message& events);
void handleUpdates(Message& updates);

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

	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//initiate network
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	//connect to server
	//client.Connect("gifts-originally.gl.at.ply.gg:9041", 1);
	client.Connect("127.0.0.1:5555", 1);

	world = World(chunkSize);
	

	Shader renderDefault("Shaders/default.vert", "Shaders/default.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");
	camera.location.z = 2.0f;

	Hitbox hitbox(glm::vec3(0, 3 ,0 ), 0.5, 0.25, 1.0, "Textures/wood.png");
	Hitbox floorHB(glm::vec3(0,-1,0), 3.0, 0.2, 6.0, "Textures/wood.png");
	Hitbox floorHB2(glm::vec3(4.87,0.000,0), 2.5, 0.2, 1.5, "Textures/wood.png");
	Hitbox floorHB3(glm::vec3(8.45,1.175,0), 1.5, 0.2, 1.5, "Textures/wood.png");
	
	//hitbox.rotation = Quaternion(glm::vec3(0,0,1), -0.5f);
	//floorHB.rotation = Quaternion(glm::vec3(1,0,0), -0.5f);
	//floorHB2.rotation = Quaternion(glm::vec3(0,0,1), 0.5f);
	RigidBody emp(0, &floorHB);

	Tank player(hitbox, Model(), 1);
	
	
	
	
	//world
	//collision map
	world.collisionMap = Model::loadModels("Models/testerMap.obj", "Models/transform.json", "Models/testerMap.mtl");


	//map
	world.map = world.collisionMap;
	

	//grid
	world.chunks.insert(world.collisionMap);

	//player
	world.player = &player;

	Message g("good");
	client.addEvent(g, false);


	//game loop
	double currentTime = 0, prevFrame = 0, prevTick = 0, lastSec = 0;
	int fpsCounter = 0;
	while (!glfwWindowShouldClose(window))
	{

		currentTime = glfwGetTime();

		//fps counter
		if (currentTime - lastSec > 1.0)
		{
			lastSec = currentTime;
			std::string title = "OPENGL FPS:" + std::to_string(fpsCounter);
			glfwSetWindowTitle(window, title.c_str());
			fpsCounter = 0;
		}

		//game tick
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick(1.0/TPS);
		}

		//frame tick
		if (currentTime - prevFrame > 1.0 / FPS)
		{
			prevFrame = currentTime;
			fpsCounter++;
			frameTick(1.0 / FPS, emp);
			draw(render3d);
		}

		glfwPollEvents();
	}
	//disconnect client
	client.Disconnect();

	//close window, glfw, network
	glfwDestroyWindow(window);
	glfwTerminate();
	WSACleanup();
	return 0;
}

void gameTick(float time)
{
	listen();
	client.sendEvents();
}
bool f = true;
void frameTick(float time, RigidBody& emp)
{
	Tank& player = *world.player;
	
	player.movement(window, time);

	//gravity
	player.physics.addForce(glm::vec3(0,-1,0) * 10.0f / player.physics.inverseMass );
	

	
	player.physics.integrate(time);

	//collision detection
	std::vector<int> chunkList = world.chunks.getData(player.hitbox);
	for (int& i : chunkList)
	{
		Collision::inside(player.physics, world.collisionMap[i]);
	}

	
	//collision resolution
	Collision::applyCollision();
	
	camera.move(player);

}

void draw(Shader& shaderProgram)
{
	// Clean the back buffer and assign the new color to it
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	

	//draw map
	for (Model& model : world.map)
	{
		model.draw(shaderProgram, camera);
	}

	//draw player
	world.player->hitbox.draw(shaderProgram, camera);
	

	// display what was drawn
	glfwSwapBuffers(window);
}

void listen()
{
	std::vector<Message> megaMessages = client.getRequests();
	for(Message& megaMessage : megaMessages)
	{
		std::string type = megaMessage.read();
		if (type == "event")
		{
			handleEvents(megaMessage);
			continue;
		}
		if (type == "update")
		{
			handleUpdates(megaMessage);
			continue;
		}
		std::cout << "undefined message type :" << type << std::endl;
	}
}

void handleEvents(Message& events)
{
	while (events.length > 0)
	{
		Message event = events.readMessage();
		int messageId = event.readSimple<int>();

		std::string header = event.read();
		std::cout << header << std::endl;
	}
}
void handleUpdates(Message& updates)
{
	while (updates.length > 0)
	{
		Message update = updates.readMessage();
		std::string header = update.read();
	}
}

