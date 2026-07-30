#include"MainPage.h"
#include"Lobby.h"

MainPage::MainPage(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	//create buttons
	createButtons();
}

void MainPage::update(GLFWwindow* window, float time)
{
	for(Button& button : buttons)
	{
		if (button.clicked(window, screenWidth, screenHeight))
		{
			button.onClick();
		}
	}
	

}

void MainPage::draw(Shader& render3d, Shader& render2d)
{
	for (Button& button : buttons)
	{
		button.draw(render2d);
	}
}

void MainPage::createButtons()
{
	buttons.push_back(Button(Square(glm::vec3(0, 0, 0), 0.2, 0.1, "Textures/blue_flag.png"), 
		[this]() {this->lobby->currentPage = 1; }));
	buttons.push_back(Button(Square(glm::vec3(0, -0.4, 0), 0.2, 0.1, "Textures/blue_flag.png"), 
		[this]() {
			this->lobby->currentPage = 2; 
			sendPlayer();
		}));
}

void MainPage::sendPlayer()
{
	Message start("new player pool");
	lobby->client->addEvent(start, false);

}


