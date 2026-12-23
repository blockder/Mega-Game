#pragma once
#include"Bar.h"
#include"Tab.h"
#include"Shop.h"
#include"VictoryDance.h"
#include"Chat.h"
class Game;

class UI
{
	friend class Shop;
public:
	Tab tab;
	Bar hpBar;
	Bar ammoBar;
	VictoryDance victorydance;
	Shop shop;
	Text kills;
	Text bombs;
	Square bigCrosshair;
	Square ultimateIcon;
	Bar ultimateBar;
	Chat chat;

	UI() = default;
	UI(Game& game);


	void update(Game& game, Tank& player);
	void draw(Shader& render2d, float aspectRatio, GLFWwindow* window);
	void updateKills(World& world);
private:
	Square bomb_icon;
	void setCrossHair(float aspectRatio);
	bool sniperMode;
	bool aimMode;

};