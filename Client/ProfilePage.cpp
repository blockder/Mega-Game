#include "ProfilePage.h"
#include"Lobby.h"
#include"EngineMath.h"
#include"MouseScroll.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/rotate_vector.hpp>
#include<glm/gtx/vector_angle.hpp>


ProfilePage::ProfilePage(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	preview = Square(glm::vec3(-0.5, 0, 0), 0.5, 1, "Textures/blank.png");
	fbo = Framebuffer(screenWidth, screenHeight);
	firstPress = false;
	startRot = glm::vec2(0);
	selectGuns = false;
	selectBase = false;
	scrollBase = 0;
	scrollGun = 0;

	//create camera
	camera = Camera(preview.scale.x * screenWidth, preview.scale.y * screenHeight);
	camera.location.z = 5.0f;


	//general buttons
	createButtons();

	//selection buttons
	createSelectionButtons();

	//load models
	models.push_back(Model("turret1", "Models/turret1.obj", "Textures/blank.png"));
	models.back().setColor(glm::vec3(0.0, 0.185, 0.0));
	models.push_back(Model("base1", "Models/base1.obj", "Textures/blank.png"));
	models.back().setColor(glm::vec3(0.0, 0.185, 0.0));
}

void ProfilePage::update(GLFWwindow* window, float time)
{
	glfwSetCursor(window, NULL);
	
	moveCamera(window);
	selectionScroll(window);

	//buttons
	for (Button& button : buttons)
	{
		if (button.clicked(window))
		{
			button.onClick();
			if (button.lockGroup > -1)
			{
				unlockGroup(buttons, button.lockGroup);
				button.lock();
			}
		}
	}

	//gun selection 
	if (selectGuns)
	{
		for (Button& button : gunbuttons)
		{
			if (button.clicked(window))
			{
				button.onClick();
				if (button.lockGroup > -1)
				{
					unlockGroup(gunbuttons, button.lockGroup);
					button.lock();
				}
			}
		}
	}

	//base selection
	if (selectBase)
	{
		for (Button& button : basebuttons)
		{
			if (button.clicked(window))
			{
				button.onClick();
				if (button.lockGroup > -1)
				{
					unlockGroup(basebuttons, button.lockGroup);
					button.lock();
				}
			}
		}
	}
}

void ProfilePage::draw(Shader& render3d, Shader& render2d)
{
	//create preview texture
	createPreviewTexture(render3d);

	//render tank preview
	preview.setTexture(fbo.texture);
	preview.draw(render2d);

	for (Button& button : buttons)
	{
		button.draw(render2d);
	}

	if (selectBase)
	{
		for (Button& button : basebuttons)
		{
			button.draw(render2d);
		}
	}
	if (selectGuns)
	{
		for (Button& button : gunbuttons)
		{
			button.draw(render2d);
		}
	}
}



void ProfilePage::createPreviewTexture(Shader& render3d)
{
	//bind fbo
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo.framebuffer);

	// Clean the back buffer and assign the new color to it
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	//render base
	getModel(lobby->user.baseName).draw(render3d, camera);

	//render top 
	getModel(lobby->user.gunName).draw(render3d, camera);

	//unBind fbo
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	glDisable(GL_DEPTH_TEST);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
}

Model& ProfilePage::getModel(std::string name)
{
	for (Model& model : models)
	{
		if (name == model.name)
			return model;
	}

	std::cout << "couldn't find model" << std::endl;
	Model empty;
	return empty;
}

glm::vec2 ProfilePage::getMouseInPreview(GLFWwindow* window)
{
	glm::vec2 mousePos = Math::getMouse(window, screenWidth, screenHeight);

	//step 1 move center
	mousePos.x -= preview.center.x;
	mousePos.y -= preview.center.y;

	//step 2 scale
	mousePos.x /= preview.scale.x;
	mousePos.y /= preview.scale.y;

	return mousePos;
}

void ProfilePage::moveCamera(GLFWwindow* window)
{
	if (!preview.inside(Math::getMouse(window, screenWidth, screenHeight)))
		return;

	//zoom
	camera.location -= camera.rotation[2] * (float)MouseScroll::deltaScroll;

	//exit if not press
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
	{
		firstPress = true;
		return;
	}

	glm::vec2 mouse = getMouseInPreview(window);
	float angleX = mouse.x - startRot.x;
	float angleY = mouse.y - startRot.y;
	
	if (!firstPress)
	{
		//rotate x
		glm::mat3 rotX = glm::rotate(glm::mat4(1), -angleX, glm::vec3(0, 1, 0));
		camera.rotation =  rotX * camera.rotation;
		camera.location = rotX * camera.location;

		//rotate y
		glm::mat3 rotY = glm::rotate(glm::mat4(1), angleY, camera.rotation[0]);
		camera.rotation = rotY * camera.rotation;
		camera.location = rotY * camera.location;
		
	}
	startRot = mouse;
	
	if (firstPress)
		firstPress = false;
}

void ProfilePage::selectionScroll(GLFWwindow* window)
{
	if (preview.inside(Math::getMouse(window, screenWidth, screenHeight)))
		return;

	int deltaScroll = MouseScroll::deltaScroll;

	//gun selection
	if (selectGuns)
	{
		bool allowedToScroll = true;
		scrollGun += deltaScroll;
		if (scrollGun < 0)
		{
			scrollGun = 0;
			allowedToScroll = false;
		}
		if (allowedToScroll)
		{
			for (Button& button : gunbuttons)
			{
				button.square.center.y -= deltaScroll * 0.1f;
			}
		}
	}

	//base selection
	if (selectBase)
	{
		bool allowedToScroll = true;
		scrollBase += deltaScroll;
		if (scrollBase < 0)
		{
			scrollBase = 0;
			allowedToScroll = false;
		}
		if (allowedToScroll)
		{
			for (Button& button : basebuttons)
			{
				button.square.center.y -= deltaScroll * 0.1f;
			}
		}
	}
}

void ProfilePage::unlockGroup(std::vector<Button>& buttons, int group)
{
	for (Button& button : buttons)
	{
		if (button.lockGroup == group)
			button.unLock();
	}
}

void ProfilePage::createSelectionButtons()
{
	std::string modelName;
	//guns
	modelName = "turret1";
	Button turret1(Square(glm::vec3(0.4, -0.7, 0), 0.2, 0.2, "Textures/button.png"), screenWidth, screenHeight,
		[this, modelName]() {this->lobby->user.gunName = modelName; });
	turret1.lockGroup = 2;
	if (lobby->user.gunName == modelName) turret1.lock();
	gunbuttons.push_back(turret1);

	//bases
	modelName = "base1";
	Button base1(Square(glm::vec3(0.4, -0.7, 0), 0.2, 0.2, "Textures/button.png"), screenWidth, screenHeight,
		[this, modelName]() {this->lobby->user.gunName = modelName; });
	base1.lockGroup = 3;
	if (lobby->user.baseName == modelName) base1.lock();
	basebuttons.push_back(base1);
}

void ProfilePage::createButtons()
{
	buttons.push_back(Button(Square(glm::vec3(0.8, -0.8, 0), 0.1, 0.1, "Textures/red_flag.png"), screenWidth, screenHeight,
		[this]() {this->lobby->currentPage = 0; }));
	buttons.push_back(Button(Square(glm::vec3(0.9, 0.6, 0), 0.1, 0.1, "Textures/button.png"), screenWidth, screenHeight,
		[this]() {selectGuns = true; selectBase = false; }));
	buttons.back().lockGroup = 1;
	buttons.push_back(Button(Square(glm::vec3(0.9, 0.8, 0), 0.1, 0.1, "Textures/button.png"), screenWidth, screenHeight,
		[this]() {selectGuns = false; selectBase = true; }));
	buttons.back().lockGroup = 1;
}



