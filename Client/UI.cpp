#include"UI.h"
#include"Game.h"


UI::UI(Game& game)
{

	//create tab
	tab = Tab(&game.world);
	tab.updatePlayerlist();

	//create bars
	hpBar = Bar(glm::vec2(0, -0.8), 0.8 * game.aspectRatio, 0.04, glm::vec3(1, 0, 0));
	ammoBar = Bar(glm::vec2(0, -0.9), 0.8 * game.aspectRatio, 0.04, glm::vec3(0, 1, 0));

	//create shop
	shop = Shop(game);
	

	//create victory dance
	victorydance = VictoryDance(&game.world);

	//kills
	kills = Text("kills: " + std::to_string(0), glm::vec3(0.5 * game.aspectRatio, 0.9, 0), 0.04, 0);

	//landmines
	bombs = Text( std::to_string(0), glm::vec3(0.2 * game.aspectRatio, 0.85, 0), 0.04, 0);
	bomb_icon = Square(glm::vec3(0.2 * game.aspectRatio, 0.9, 0), 0.1, 0.1, "Textures/bomb_icon.png");

	//chat
	chat = Chat(glm::vec3(-0.7 * game.aspectRatio, 0, 0), 0.3 * game.aspectRatio, 0.4, 10, 15);
	
}

void UI::draw(Shader& render2d, float aspectRatio, GLFWwindow* window)
{
	ammoBar.draw(render2d, aspectRatio);
	hpBar.draw(render2d, aspectRatio);
	kills.draw(render2d, aspectRatio);
	bomb_icon.draw(render2d, aspectRatio);
	bombs.draw(render2d, aspectRatio);
	shop.moneyDisplay.draw(render2d, aspectRatio);
	chat.draw(render2d, aspectRatio);

	if (shop.open)
		shop.draw(render2d, aspectRatio);

	if (victorydance.active)
		victorydance.draw(render2d, aspectRatio);

	if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS)
		tab.draw(render2d, aspectRatio);
}

void UI::updateKills(World& world)
{
	unsigned int killCount = world.getPlayer(world.myId).killCount;
	kills.changeText("kills: " + std::to_string(killCount));
}


