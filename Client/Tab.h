#pragma once
#include"Text.h"
#include"Packets.h"

class World;

class Tab
{
public:
	World* world;
	std::vector<Text> blueTeam;
	std::vector<Text> redTeam;
	Text redScore;
	Text blueScore;
	Square background;
	Text kills;

	Tab() = default;
	Tab(World* world);

	void draw(Shader& shaderProgram, float aspectRatio);

	void updatePlayerlist();
	void updateScore();
	void updateKills();
private:
	void updateSize();

};