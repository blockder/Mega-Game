#include "Lobby.h"
#include"MainPage.h"
#include"ProfilePage.h"
#include"MouseScroll.h"

Lobby::Lobby(GLFWwindow* window, int screenWidth, int screenHeight)
{
	this->window = window;
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	currentPage = 0;
	user = Profile("allon", "base1", "turret1");

	//create pages
	pages.push_back(std::make_unique<MainPage>(this, screenWidth, screenHeight));
	pages.push_back(std::make_unique<ProfilePage>(this, screenWidth, screenHeight));
}

void Lobby::start()
{
	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glDisable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//connect to server
	//client.Connect("gifts-originally.gl.at.ply.gg:9041", 1);
	client.Connect("127.0.0.1:5555", 1);

}


int Lobby::enter()
{
	start();

	//load shaders
	Shader render2d("Shaders/render2d.vert", "Shaders/render2d.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");


	//loop
	double currentTime = 0, prevFrame = 0;
	while (!glfwWindowShouldClose(window))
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

	//disconnect client
	client.Disconnect();
	return 0;
}

void Lobby::update(float time)
{
	pages[currentPage]->update(window, time);
	MouseScroll::deltaScroll = 0;
}

void Lobby::draw(Shader& render3d, Shader& render2d)
{
	// Clean the back buffer and assign the new color to it
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	pages[currentPage]->draw(render3d, render2d);


	// display what was drawn
	glfwSwapBuffers(window);
}
