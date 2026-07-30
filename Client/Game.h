#pragma once
#include"World.h"
#include"Camera.h"
#include"Client.h"


class Game 
{
public:
	//window settings
	GLFWwindow* window;
	int screenWidth;
	int screenHeight;

	//network settings
	Network::Client* client;

	//game settings
	int FPS = 60;
	int TPS = 20;
	float chunkSize = 1.0f;
	Camera camera;
	World world;

	
	Game(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight);

	int enter();
private:
	void start();
	void gameTick(float time);
	void frameTick(float time);
	void draw(Shader& render3d, Shader& render2d, Shader& effect3d);
	void listen();
	void handleEvents(Message& events);
	void handleUpdates(Message& updates);
};
