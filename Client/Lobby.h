#pragma once
#include <memory>
#include"Button.h"
#include"Client.h"
#include"Page.h"
#include"Profile.h"

class Lobby
{
public:
	//window settings
	GLFWwindow* window;
	int screenWidth;
	int screenHeight;

	//network settings
	Network::Client* client;
	
	//lobby settings
	int FPS = 60;

	//lobby objects
	std::vector<std::unique_ptr<Page>> pages;
	int currentPage;
	Profile user;


	Lobby(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight);

	int enter();
private:
	void start();
	void update(float time);
	void draw(Shader& render3d, Shader& render2d);


};