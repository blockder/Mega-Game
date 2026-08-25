#include"MainPage.h"
#include"Lobby.h"


MainPage::MainPage(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	//create buttons
	createButtons();

	//create squares
	hello  = Text("hello " + lobby->session->user.username, glm::vec3(0.9 - lobby->session->user.username.length() * 0.03, 0.9, 0), 0.05, 0);
	hello.setColor(glm::vec3(0, 0, 0.1));

}

void MainPage::update(GLFWwindow* window, float time)
{
	glfwSetCursor(window, NULL);

	navigate.click(window, screenWidth, screenHeight);
	

}

void MainPage::draw(Shader& render3d, Shader& render2d)
{
	navigate.draw(render2d, aspectRatio);

	hello.draw(render2d, aspectRatio);
}

void MainPage::createButtons()
{
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0, 0, 0), 0.3, 0.1, "Textures/button.png"), "tank", 0.05, 0.3,
		[this]() {this->lobby->currentPage = 1; }));
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0, -0.4, 0), 0.3, 0.1, "Textures/button.png"), "start game", 0.05, 0.3,
		[this]() {
			this->lobby->currentPage = 2; 
			sendPlayer();
		}));

	navigate.add(buttons);
}

void MainPage::sendPlayer()
{
	Message start("new player pool");
	start.add(lobby->session->user.username);
	lobby->client->addEvent(start, false);

}


