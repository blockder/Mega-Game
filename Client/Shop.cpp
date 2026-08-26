#include"Shop.h"
#include"Game.h"

Shop::Shop(Game* game)
{
	this->window = game->window;
	this->player = &game->world.players[0];
	this->aspectRatio = game->aspectRatio;
	open = false;
	canPress = true;
	coins = 0;

	//background
	background = Square(glm::vec3(0), 0.8, 0.8, "Textures/blank.png");
	background.setColor(glm::vec3(0.2, 0.1, 0.05));
	createButtons();
}


void Shop::update()
{
	//open shop
	if (glfwGetKey(window, GLFW_KEY_I) == GLFW_RELEASE)
		canPress = true;
	if (canPress && glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
	{
		canPress = false;
		open = !open;
	}
	if (!open)
		return;

}
void Shop::draw(Shader& render2d)
{
	background.draw(render2d, aspectRatio);
	
}

void Shop::createButtons()
{

}