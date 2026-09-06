#include"UI.h"
#include"Game.h"


UI::UI(Game& game)
{
	this->window = game.window;
	this->screenWidth = game.screenWidth;
	this->screenHeight = game.screenHeight;
	this->aspectRatio = game.aspectRatio;

	//create tab
	tab = Tab(&game.world);
	tab.updatePlayerlist();

	//create bars
	hpBar = Bar(glm::vec2(0, -0.8), 0.8 * aspectRatio, 0.04, glm::vec3(1, 0, 0));
	ammoBar = Bar(glm::vec2(0, -0.9), 0.8 * aspectRatio, 0.04, glm::vec3(0, 1, 0));

	//create shop
	shop = Shop(&game);
	money = Text("coins 0", glm::vec3(0.8 * aspectRatio, 0.9, 0), 0.05, 0.1);
	updateCoins(shop.coins);

	//create victory dance
	victorydance = VictoryDance(&game.world);
}

void UI::draw(Shader& render2d)
{
	ammoBar.draw(render2d, aspectRatio);
	hpBar.draw(render2d, aspectRatio);
	money.draw(render2d, aspectRatio);

	if (shop.open)
		shop.draw(render2d, aspectRatio);

	if (victorydance.active)
		victorydance.draw(render2d, aspectRatio);
}

void UI::updateCoins(int coins)
{
	shop.coins = coins;
	money = Text("coins " + std::to_string(coins), money.center, money.height, money.maxWidth);
}

bool UI::addCoins(int coins)
{
	if (shop.coins + coins < 0)
		return false;
	updateCoins(shop.coins + coins);
	return true;
}
