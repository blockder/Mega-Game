#pragma once
#include"Text.h"
#include"Packets.h"
#include"Timer.h"

class World;
class Camera;
class Game;

class VictoryDance
{
public:
	bool active;
	Timer timer;
	Text winner;
	Text topKiller;

	VictoryDance() = default;
	VictoryDance(World* world);

	void draw(Shader& render2d, float aspectRatio);

	void danceAnimation(Game& game);
	void startAnimation();

private:
	World* world;

};