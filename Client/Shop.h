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
	friend class Tank;
public:
	bool open;
	int coins;
	Text moneyDisplay;


	Shop() = default;
	Shop(Game& game);
	void createButtons(Tank& mainPlayer, UI& menu);

	void update(GLFWwindow* window, int screenWidth, int screenHeight);
	void draw(Shader& render2d, float aspectRatio);
	void reset();
	void updateCoins(int coins);
	bool addCoins(int coins);
private:
	//access
	bool canPress;

	//UI
	Square background;
	Text healPrice;

	//buttons
	std::deque<std::unique_ptr<Button>> buttons;
	std::vector<Item> items;


};
