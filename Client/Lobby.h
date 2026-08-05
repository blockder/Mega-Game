#pragma once
#include <memory>
#include"Button.h"
#include"Client.h"
#include"Page.h"
#include"Profile.h"
#include"Session.h"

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
	Session* session;
	std::vector<std::unique_ptr<Page>> pages;
	int currentPage;
	Profile user;


	Lobby(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight, Session& session);

	int enter(int startingPage);
	void exit();
private:
	void start(int startingPage);
	void update(float time);
	void draw(Shader& render3d, Shader& render2d);


};