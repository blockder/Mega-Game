#pragma once
#include"Bar.h"
#include"Tab.h"
#include"Shop.h"
#include"VictoryDance.h"
class Game;

class UI
{
	
public:
	Tab tab;
	Bar hpBar;
	Bar ammoBar;
	VictoryDance victorydance;
	Shop shop;

	UI() = default;
	UI(Game& game);

	void draw(Shader& render2d);
	void updateCoins(int coins);
	bool addCoins(int coins);
private:
	GLFWwindow* window;
	int screenWidth;
	int screenHeight;
	float aspectRatio;
	Text money;

};