#include"Shop.h"
#include"Game.h"
#include"UI.h"

Shop::Shop(Game* game)
{
	this->game = game;
	this->player = &game->world.players[0];
	open = false;
	canPress = true;
	coins = 0;

	//background
	background = Square(glm::vec3(0), 0.8, 0.8, "Textures/blank.png");
	background.setColor(glm::vec3(0.2, 0.1, 0.05));

}




void Shop::update(GLFWwindow* window)
{
	//open shop
	if (glfwGetKey(window, GLFW_KEY_I) == GLFW_RELEASE)
		canPress = true;
	if (canPress && glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
	{
		canPress = false;
		open = !open;
		glfwSetCursor(window, NULL);
	}
	if (!open)
		return;

	glfwSetCursor(window, NULL);

	//exit
	buttons[0]->clicked(window, game->screenHeight, game->screenHeight);

	//heal
	buttons[1]->clicked(window, game->screenHeight, game->screenHeight);


	//rest of buttons
	for (Item& item : items)
	{
		item.click(game->menu, window, game->screenHeight, game->screenHeight);
	}


}
void Shop::draw(Shader& render2d, float aspectRatio)
{
	background.draw(render2d, aspectRatio);
	for (std::unique_ptr<Button>& button : buttons)
	{
		button->draw(render2d, aspectRatio);
	}
	healPrice.draw(render2d, aspectRatio);
	for (Item& item : items)
	{
		item.draw(render2d, aspectRatio);
	}
	
}

void Shop::createButtons()
{
	//create Items
	items.push_back(Item(5, 2));
	items.push_back(player->gun->getUpgradeItem());
	items.push_back(Item(3, 5));
	Item* maxHPP = &items[0];
	Item* gunIP = &items[1];
	Item* speedIP = &items[2];

	//create buttons
	std::unique_ptr<Button> exit = std::make_unique<TextButton>(Square(glm::vec3(0.6, -0.6, 0), 0.1, 0.1, "Textures/button.png"), "exit", 0.1, 0.1,
		[this]() {open = false; });
	std::unique_ptr<Button> heal = std::make_unique<Button>(Square(glm::vec3(-0.4, 0, 0), 0.1, 0.1, "Textures/fullheart_icon.png"),
		[this]() {
			if (player->health +1 <= player->base.maxHealth && game->menu.addCoins(-2))
			{
				player->health += 1;
			}});
	healPrice = Text("-2", heal->square.center + glm::vec3(0,-0.08,0), 0.04, 0);
	std::unique_ptr<Button> maxHP = std::make_unique<Button>(Square(glm::vec3(-0.1, 0, 0), 0.1, 0.1, "Textures/heart_icon.png"), 
		[this, maxHPP]() {
		player->base.maxHealth += 2 * (maxHPP->level+1);
		player->base.bonusMaxHealth += 2 * (maxHPP->level + 1); });
	std::unique_ptr<Button> gunUpgrade = std::make_unique<Button>(player->gun->getUpgradeButton(gunIP));
	gunUpgrade->setPos(0.2, 0);
	gunUpgrade->square.setTexture(Mesh::loadTexture("Textures/cannon_icon.png"));
	std::unique_ptr<Button> speedButton = std::make_unique<Button>(Square(glm::vec3(0.5, 0, 0), 0.1, 0.1, "Textures/boots_icon.png"),
		[this, speedIP]() {
			player->base.speed += 10 * speedIP->level * speedIP->level;
		});

	//set buttons to items
	items[0].setButton(maxHP.get());
	items[1].setButton(gunUpgrade.get());
	items[2].setButton(speedButton.get());
	

	buttons.push_back(std::move(exit));
	buttons.push_back(std::move(heal));
	buttons.push_back(std::move(maxHP));
	buttons.push_back(std::move(gunUpgrade));
	buttons.push_back(std::move(speedButton));


}

void Shop::reset()
{
	open = false;
	/*for (Item& item : items)
	{
		item.reset();
	}*/
}