#pragma once

#include"Bar.h"
#include"Text.h"

class Button;
class Shop;

class Item
{
public:
	Button* button;
	Bar bar;
	int price;
	int priceIncrease;
	unsigned int level;
	unsigned int maxLevel;
	Text priceDisplay;

	Item() = default;
	Item(unsigned int maxAmount, int price, int priceIncrease);
	void setButton(Button* button);

	void draw(Shader& render2d, float aspectRatio);

	void click(Shop& shop, GLFWwindow* window, int screenWidth, int screenHeight);
	void addLevels(int levels);
	void setPrice(int price);
	void reset();
private:

};