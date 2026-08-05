#include "Lobby.h"
#include"MainPage.h"
#include"ProfilePage.h"
#include"Input.h"
#include"MatchMaker.h"
#include"CreateAccount.h"

Lobby::Lobby(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight, Session& session)
{
	this->window = window;
	this->client = &client;
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	this->session = &session;
	user = Profile("allon", "base1", "turret1");

	//create pages
	pages.push_back(std::make_unique<MainPage>(this, screenWidth, screenHeight));
	pages.push_back(std::make_unique<ProfilePage>(this, screenWidth, screenHeight));
	pages.push_back(std::make_unique<MatchMaker>(this, screenWidth, screenHeight));
	pages.push_back(std::make_unique<CreateAccount>(this, screenWidth, screenHeight));

}

void Lobby::start(int startingPage)
{
	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glDisable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//reset matchMaker page
	currentPage = startingPage;
	pages[2] = std::make_unique<MatchMaker>(this, screenWidth, screenHeight);

}


int Lobby::enter(int startingPage)
{
	start(startingPage);

	//load shaders
	Shader render2d("Shaders/render2d.vert", "Shaders/render2d.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");


	//loop
	double currentTime = 0, prevFrame = 0;
	while (!glfwWindowShouldClose(window) && session->mode == 0)
	{
		currentTime = glfwGetTime();

		//frame tick
		if (currentTime - prevFrame > 1.0 / FPS)
		{
			prevFrame = currentTime;
			update(1.0 / FPS);
			draw(render3d, render2d);
		}

		glfwPollEvents();
	}

	return 0;
}

void Lobby::update(float time)
{
	pages[currentPage]->update(window, time);
	Input::scroll = 0;
	Input::character = 0;
	client->sendEvents();
}

void Lobby::draw(Shader& render3d, Shader& render2d)
{
	// Clean the back buffer and assign the new color to it
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	pages[currentPage]->draw(render3d, render2d);


	// display what was drawn
	glfwSwapBuffers(window);
}

void Lobby::exit()
{
	session->mode = 1;
	session->username = user.username;
	session->baseName = user.baseName;
	session->gunName = user.gunName;
}
