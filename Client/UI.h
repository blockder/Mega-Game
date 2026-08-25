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
	Shop shop;
	VictoryDance victorydance;

	UI() = default;
	UI(Game& game);

	void draw(Shader& render2d);
private:
	GLFWwindow* window;
	int screenWidth;
	int screenHeight;
	float aspectRatio;

};