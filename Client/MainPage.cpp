#include"MainPage.h"
#include"Lobby.h"

MainPage::MainPage(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	//create buttons
	createButtons();

	//create squares
	hello  = Text("hello " + lobby->user.username, glm::vec3(0.9 - lobby->user.username.length() * 0.03, 0.9, 0), 0.05);
	hello.setColor(glm::vec3(0, 0, 0.1));

}

void MainPage::update(GLFWwindow* window, float time)
{
	glfwSetCursor(window, NULL);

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

	hello.draw(render2d);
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
	start.add(lobby->user.username);
	lobby->client->addEvent(start, false);

}


