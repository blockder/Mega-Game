#include"CreateAccount.h"
#include"Input.h"
#include"Lobby.h"
#include"MainPage.h"


CreateAccount::CreateAccount(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	username = "";
	usernameField = Text(username, glm::vec3(0), textHeight, usernameBackground.width);
	delTimer = Timer(40);
	firstDel = true;

	//fields
	usernameBackground = Square(glm::vec3(0), 0.5, 0.05, "Textures/blank.png");

	//marker
	marker = Square(glm::vec3(-usernameBackground.width,0,0), 0.005, 0.05, "Textures/blank.png");
	marker.setColor(glm::vec3(0));
	switchMarker = Timer(30);
	showMarker = true;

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
		updateUsername();

		//change marker state
		if (!switchMarker.step())
		{
			showMarker = !showMarker;
			switchMarker.reset();
		}
	}

	
}

void CreateAccount::draw(Shader& render3d, Shader& render2d)
{
	for (std::unique_ptr<Button>& button : buttons)
	{
		button->draw(render2d, aspectRatio);
	}
	usernameBackground.draw(render2d, aspectRatio);
	usernameField.draw(render2d, aspectRatio);

	if (selectedField == 1 && showMarker)
	{
		marker.draw(render2d, aspectRatio);
	}
}



void CreateAccount::createButtons()
{
	buttons.push_back(std::make_unique<Button>(usernameBackground, [this]() {selectedField = 1; }));
	buttons.back()->enableEffect = false;
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0,-0.2,0), 0.3, 0.05, "Textures/button.png"), "sign up", 0.04, 0.3,
		[this]() {
		if (username.length() == 0)	return;
	lobby->currentPage = 0;
	lobby->session->user.username = username;
	lobby->pages[0] = std::make_unique<MainPage>(lobby, screenWidth, screenHeight);
	}));
}

void ::CreateAccount::updateUsername()
{
	//key press
	int key = Input::key;
	int character = Input::character;

	//add character
	if (character <=126 && character >= 32 && username.size() < 10)
	{
		username.push_back(character);
		setUsername(username);
	}

	//delete
	if (key == GLFW_KEY_BACKSPACE && username.length() > 0)
	{
		if (!delTimer.step() || firstDel)
		{
			firstDel = false;
			username.erase(username.end() - 1);
			setUsername(username);
		}
	}
	if (key == -1)
	{
		firstDel = true;
		delTimer.reset();
	}
}

void CreateAccount::setUsername(std::string username)
{
	usernameField = Text(username, glm::vec3(0), textHeight, usernameBackground.width);
	usernameField.setColor(glm::vec3(0));
	usernameField.setPos(glm::vec3(usernameBackground.center.x - usernameBackground.width + usernameField.width,0,0));

	//update marker position
	marker.center = usernameField.center + glm::vec3(1, 0, 0) * (usernameField.width + 0.01f);
}
