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
	hpBar = Bar(glm::vec2(0, -0.8), 0.8, 0.04, glm::vec3(1, 0, 0));
	ammoBar = Bar(glm::vec2(0, -0.9), 0.8, 0.04, glm::vec3(0, 1, 0));

	//create shop
	shop = Shop(&game);

	//create victory dance
	victorydance = VictoryDance(&game.world);
}

void UI::draw(Shader& render2d)
{
	ammoBar.draw(render2d, aspectRatio);
	hpBar.draw(render2d, aspectRatio);
	
	if (shop.open)
		shop.draw(render2d);

	if (victorydance.active)
		victorydance.draw(render2d, aspectRatio);
}