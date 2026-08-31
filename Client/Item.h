#pragma once

#include"Bar.h"
#include"Button.h"
#include"Text.h"

class UI;

class Item
{
public:
	Button* button;
	Bar bar;
	int price;
	unsigned int level;
	unsigned int maxLevel;
	Text priceDisplay;

	Item() = default;
	Item(unsigned int maxAmount, int price);
	void setButton(Button* button);

	void draw(Shader& render2d, float aspectRatio);

	void click(UI& menu, GLFWwindow* window, int screenWidth, int screenHeight);
	void reset();
private:

};