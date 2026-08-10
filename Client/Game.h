#pragma once
#include"World.h"
#include"Camera.h"
#include"Client.h"
#include"Session.h"

class Text;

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
	float chunkSize = 10.0f;
	Camera camera;
	World world;
	Session* session;

	
	Game(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight, Session& sesion);

	int enter();
	void exit();
private:
	void start();
	void gameTick(float time);
	void frameTick(float time);
	void draw(Shader& render3d, Shader& render2d, Shader& effect3d);
	void listen();
	void handleEvents(Message& events);
	void handleUpdates(Message& updates);
};
