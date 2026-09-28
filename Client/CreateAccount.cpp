#include"CreateAccount.h"
#include"Input.h"
#include"Lobby.h"
#include"MainPage.h"


CreateAccount::CreateAccount(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	username = TextField(glm::vec3(0), 0.5, 0.05, 15, 30);

	createButtons();
}

void CreateAccount::update(GLFWwindow* window, float time)
{
	glfwSetCursor(window, NULL);

	for (std::unique_ptr<Button>& button : buttons)
	{
		button->clicked(window, screenWidth, screenHeight);
			
	}


	if (selectedField == 1)
	{
		username.update(); 
	}

	
}

void CreateAccount::draw(Shader& render3d, Shader& render2d)
{
	for (std::unique_ptr<Button>& button : buttons)
	{
		button->draw(render2d, aspectRatio);
	}

	username.draw(render2d, aspectRatio);
}



void CreateAccount::createButtons()
{
	buttons.push_back(std::make_unique<Button>(username.background, [this]() {selectedField = 1; }));
	buttons.back()->enableEffect = false;
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0,-0.2,0), 0.3, 0.05, "Textures/button.png"), "sign up", 0.04, 0.3,
		[this]() {
		if (username.input.length() == 0)	return;
	lobby->currentPage = 0;
	lobby->session->user.username = username.input;
	lobby->pages[0] = std::make_unique<MainPage>(lobby, screenWidth, screenHeight);
	}));
}


