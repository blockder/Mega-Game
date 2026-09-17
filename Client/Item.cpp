#include"Item.h"
#include"Shop.h"
#include"Button.h"

Item::Item(unsigned int maxLevel, int price)
{
	this->price = price;
	this->maxLevel = maxLevel;
	level = 0;
}

void Item::setButton(Button* button)
{
	this->button = button;
	bar = Bar(button->square.center + glm::vec3(0, -button->square.height - 0.02, 0), button->square.width, 0.02, glm::vec3(1));
	bar.setProgress(0);
	priceDisplay = Text("-"+std::to_string(price), button->square.center + glm::vec3(0, -0.08, 0), 0.04, 0);
}
void Item::click(Shop& shop, GLFWwindow* window, int screenWidth, int screenHeight)
{
	if (level == maxLevel || shop.coins < price)
		return;
	if (button->clicked(window, screenWidth, screenHeight))
	{
		addLevels(1);
		shop.addCoins(-price);
		priceDisplay.changeText("-" + std::to_string(price));
	}
	

}
void Item::reset()
{
	level = 0;
	bar.setProgress(0);
}


void Item::draw(Shader& render2d, float aspectRatio)
{
	//button->draw(render2d, aspectRatio);
	bar.draw(render2d, aspectRatio);
	priceDisplay.draw(render2d, aspectRatio);
}

void Item::addLevels(int levels)
{
	level = glm::max(0, int(level) + levels);
	bar.setProgress(float(level) / maxLevel);
}
