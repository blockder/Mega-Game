#pragma once
#include"Button.h"
#include"TextButton.h"
#include"ButtonGroup.h"

class Game;
class Tank;

class Shop
{
public:
	bool open;
	std::deque<std::unique_ptr<Button>> buttons;
	Square background;
	int coins;


	Shop() = default;
	Shop(Game* game);

	void update();
	void draw(Shader& render2d);
private:
	//access
	Tank* player;
	GLFWwindow* window;
	float aspectRatio;

	void createButtons();

	bool canPress;

};
