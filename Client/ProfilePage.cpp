#include "ProfilePage.h"
#include"Lobby.h"
#include"EngineMath.h"
#include"Input.h"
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
	select = 0;
	scrollBase = 0;
	scrollGun = 0;
	scrollColor = 0;


	//create camera
	camera = Camera(preview.scale.x * 10 , preview.scale.y * 10);
	camera.location.z = 5.0f;


	//general buttons
	createButtons();

	//selection buttons
	createSelectionButtons();

	//load models
	models.push_back(Model("pistolGun", "Models/pistolGun.obj", "Textures/blank.png"));
	models.push_back(Model("lazerGun", "Models/lazerGun.obj", "Textures/blank.png"));
	models.push_back(Model("sniperGun", "Models/sniperGun.obj", "Textures/blank.png"));
	models.push_back(Model("minigun", "Models/minigun.obj", "Textures/blank.png"));
	models.push_back(Model("flameGun", "Models/flameGun.obj", "Textures/blank.png"));
	models.push_front(Model("base1", "Models/base1.obj", "Textures/blank.png"));
	models.push_front(Model("base2", "Models/base2.obj", "Textures/blank.png"));
	models.push_front(Model("base3", "Models/base3.obj", "Textures/blank.png"));
	models.push_back(Model("base4", "Models/base4.obj", "Textures/blank.png"));
	models.push_back(Model("base5", "Models/base5.obj", "Textures/blank.png"));
	

	//set preview
	base = &getModel(lobby->session->user.baseName);
	gun = &getModel(lobby->session->user.gunName);
	base->setColor(lobby->session->user.tankColor);
	gun->setColor(lobby->session->user.tankColor);
}

void ProfilePage::update(GLFWwindow* window, float time)
{
	glfwSetCursor(window, NULL);
	
	moveCamera(window);
	selectionScroll(window);
	camera.updateState();

	//buttons
	buttons[0]->clicked(window, screenWidth, screenHeight);
	selection.autoLock(window, screenWidth, screenHeight);

	switch (select)
	{
	//guns
	case 0:
		gunSel.autoLock(window, screenWidth, screenHeight);
		break;
	//bases
	case 1:
		baseSel.autoLock(window, screenWidth, screenHeight);
		break;
	//colors
	case 2:
		colorSel.autoLock(window, screenWidth, screenHeight);
		break;
	}
	
}

void ProfilePage::draw(Shader& render3d, Shader& render2d)
{
	//create preview texture
	createPreviewTexture(render3d);

	//render tank preview
	preview.setTexture(fbo.texture);
	preview.draw(render2d, aspectRatio);

	selection.draw(render2d, aspectRatio);
	buttons[0]->draw(render2d, aspectRatio);

	switch (select)
	{
	case 0:
		gunSel.draw(render2d, aspectRatio);
		break;
	case 1:
		baseSel.draw(render2d, aspectRatio);
		break;
	case 2:
		colorSel.draw(render2d, aspectRatio);
		break;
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
	base->draw(render3d, camera);

	//render top 
	gun->draw(render3d, camera);

	//unBind fbo
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	glDisable(GL_DEPTH_TEST);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
}

Model& ProfilePage::getModel(std::string name)
{
	for (Model& model : models)
	{
		if (model.name == name)
			return model;
	}

	std::cout << "couldn't find model:" << name << std::endl;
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
	camera.location -= camera.rotation[2] * (float)Input::scroll;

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

	int deltaScroll = Input::scroll;

	switch (select)
	{

	//guns
	case 0:
	{
		int maxScroll = gunSel.buttons.size() * int(0.45f / 0.1f) - 16;
		if (scrollGun + deltaScroll >= 0 && scrollGun + deltaScroll <= maxScroll)
		{
			scrollGun += deltaScroll;
			gunSel.doFunc([&deltaScroll](Button* button) {button->square.center.y -= deltaScroll * 0.1f; });
		}
		break;
	}

	//bases
	case 1:
	{
		int maxScroll = baseSel.buttons.size() * int(0.45f / 0.1f) - 16;
		if (scrollBase + deltaScroll >= 0 && scrollBase + deltaScroll <= maxScroll)
		{
			scrollBase += deltaScroll;
			baseSel.doFunc([&deltaScroll](Button* button) {button->square.center.y -= deltaScroll * 0.1f; });
		}
		break;
	}
	case 2:
	{
		int maxScroll = colorSel.buttons.size() * int(0.45f / 0.1f) - 14;
		if (scrollColor + deltaScroll >= 0 && scrollColor + deltaScroll <= maxScroll)
		{
			scrollColor += deltaScroll;
			colorSel.doFunc([&deltaScroll](Button* button) {button->square.center.y -= deltaScroll * 0.1f; });

		}
		break;
	}
	}
}



void ProfilePage::createSelectionButtons()
{
	//guns
	createGunButton("sniperGun", "Textures/sniper_icon.png");
	createGunButton("pistolGun", "Textures/pistol_icon.png");
	createGunButton("lazerGun", "Textures/lazer_icon.png");
	createGunButton("minigun", "Textures/minigun_icon.png");
	createGunButton("flameGun", "Textures/flameGun_icon.png");

	//bases
	createBaseButton("base1", "Textures/base1_icon.png");
	createBaseButton("base2", "Textures/base2_icon.png");
	createBaseButton("base3", "Textures/base3_icon.png");
	createBaseButton("base4", "Textures/base4_icon.png");
	createBaseButton("base5", "Textures/base5_icon.png");

	//textures
	createColorButton(glm::vec3(0.65f, 0.67f, 0.70f));
	createColorButton(glm::vec3(0.6, 0.2, 0.08));
	createColorButton(glm::vec3(0.2, 0.2, 0.3));
	createColorButton(glm::vec3(0.2, 0.76, 0.315));
	createColorButton(glm::vec3(0.14, 0.46, 0.835));
	createColorButton(glm::vec3(0.35f, 0.20f, 0.10f));
	createColorButton(glm::vec3(0.9f, 0.25f, 0.5f));
	createColorButton(glm::vec3(0.0, 0.185, 0.0));
	createColorButton(glm::vec3(0.11, 0.1, 0.1));
}

void ProfilePage::createColorButton(glm::vec3 color)
{
	float y = colorSel.buttons.size() * 0.45f - 0.7f;
	Button colorButton(Square(glm::vec3(0.4, y, 0), 0.2, 0.2, "Textures/blank.png"),
		[this, color]() {
	this->lobby->session->user.tankColor = color;
	this->gun->setColor(color);
	this->base->setColor(color); });
	colorButton.square.setColor(color);
	colorButton.enableEffect = false;
	if (lobby->session->user.tankColor == color) colorButton.lock();
	buttons.push_back(std::make_unique<Button>(colorButton));
	colorSel.add(buttons.back());
}

void ProfilePage::createBaseButton(std::string modelName, const char* texture)
{
	float y = baseSel.buttons.size() * 0.45f - 0.7f;
	Button base1(Square(glm::vec3(0.4, y, 0), 0.2, 0.2, texture),
		[this, modelName]() {this->lobby->session->user.baseName = modelName;
	this->base = &getModel(modelName); 
	this->base->setColor(lobby->session->user.tankColor); });
	if (lobby->session->user.baseName == modelName) base1.lock();
	buttons.push_back(std::make_unique<Button>(base1));
	baseSel.add(buttons.back());
}

void ProfilePage::createGunButton(std::string modelName, const char* texture)
{
	float y = gunSel.buttons.size() * 0.45f - 0.7f;
	Button turret1(Square(glm::vec3(0.4, y, 0), 0.2, 0.2, texture),
		[this, modelName]() {this->lobby->session->user.gunName = modelName;
	this->gun = &getModel(modelName);
	this->gun->setColor(lobby->session->user.tankColor);});
	if (lobby->session->user.gunName == modelName) turret1.lock();
	buttons.push_back(std::make_unique<Button>(turret1));
	gunSel.add(buttons.back());
}



void ProfilePage::createButtons()
{
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0.9, 0.8, 0), 0.1, 0.1, "Textures/button.png"), "gun", 0.04, 0.1,
		[this]() {select = 0; }));
	buttons.back()->lock();
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0.9, 0.6, 0), 0.1, 0.1, "Textures/button.png"), "base", 0.04f, 0.1,
		[this]() {select = 1; }));
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0.9, 0.4, 0), 0.1, 0.1, "Textures/button.png"), "color", 0.04, 0.1,
		[this]() {select = 2; }));
	
	selection.add(buttons);

	//return buttons
	buttons.push_front(std::make_unique<TextButton>(Square(glm::vec3(0.9, -0.8, 0), 0.1, 0.1, "Textures/button.png"), "back", 0.04f, 0.1,
		[this]() {this->lobby->currentPage = 0; }));
	
}



