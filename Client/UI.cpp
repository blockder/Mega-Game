#include"UI.h"
#include"Game.h"
#include"Sniper.h"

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

	//sniper stuff
	bigCrosshair = Square(glm::vec3(0), 1, 1, "Textures/big_crosshair.png");
	setCrossHair(game.aspectRatio);
	ultimateIcon = Square(glm::vec3(0.5, -0.5, 0), 0.1, 0.1, "Textures/button.png");
	ultimateIcon.color = glm::vec3(5);
	ultimateBar = Bar(glm::vec2(0.5, -0.6), 0.1, 0.01, glm::vec3(0.45, 0.55, 1.00));
	ultimateBar.setProgress(0);
	
}

void UI::update(Game& game, Tank& player)
{
	if (player.health > 0 && !chat.writeMode)
		shop.update(game.window, game.screenWidth, game.screenHeight);
	hpBar.setProgress(player.health / player.base.maxHealth);
	
	//sniper case
	if (player.gun->type == GunType::sniper)
	{
		Sniper* sniper = (Sniper*)player.gun.get();
		aimMode = sniper->aimMode;
		sniperMode = true;
		if (ultimateBar.t < 1)
		{
			ultimateBar.addProgress(1.0 / 1200);
		}
	}
	else
	{
		sniperMode = false;
		aimMode = false;
	}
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

	//sniper stuff
	if(sniperMode)
	{
		ultimateIcon.draw(render2d, aspectRatio);
		ultimateBar.draw(render2d, aspectRatio);
		if (aimMode)
		{
			bigCrosshair.draw(render2d, 1);
		}

	}
	
}

void UI::updateKills(World& world)
{
	unsigned int killCount = world.getPlayer(world.myId).killCount;
	kills.changeText("kills: " + std::to_string(killCount));
}
void UI::setCrossHair(float aspectRatio)
{
	bigCrosshair.setUV(glm::vec2(aspectRatio, 1), glm::vec2(-aspectRatio / 2 + 0.5, 0));

	glTextureParameteri(bigCrosshair.getTexture(), GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTextureParameteri(bigCrosshair.getTexture(), GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

