#pragma once
#include"Button.h"
#include"TextButton.h"
#include"ButtonGroup.h"
#include"Item.h"

class Game;
class Tank;
class UI;

class Shop
{

public:
	bool open;
	int coins;


	Shop() = default;
	Shop(Game* game);
	void createButtons();

	void update(GLFWwindow* window);
	void draw(Shader& render2d, float aspectRatio);
	void reset();
private:
	//access
	Tank* player;
	Game* game;
	bool canPress;

	//UI
	Square background;
	Text healPrice;


	//buttons
	std::deque<std::unique_ptr<Button>> buttons;
	std::vector<Item> items;


};
