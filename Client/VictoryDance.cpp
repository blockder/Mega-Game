#include"VictoryDance.h"
#include"World.h"
#include"Camera.h"
#include"Game.h"

VictoryDance::VictoryDance(World* world)
{
	this->world = world;
	active = false;
	timer = Timer(300);
	winner = Text(" team won", glm::vec3(0, 0.5, 0), 0.1, 0.8);
	topKiller = Text("MVP:", glm::vec3(0, 0, 0), 0.08, 0.8);
}

void VictoryDance::draw(Shader& render2d, float aspectRatio)
{
	winner.draw(render2d, aspectRatio);
	topKiller.draw(render2d, aspectRatio);

}

void VictoryDance::danceAnimation(Game& game)
{
	if (timer.step())
		return;
	game.exit();

}

void VictoryDance::startAnimation()
{
	active = true;
	
	//winner team
	glm::vec3 teamColor(1, 0, 0);
	std::string winnerTeam = "red";
	if (world->blue.teamScore > world->red.teamScore)
	{
		winnerTeam = "blue";
		teamColor = glm::vec3(0, 0, 1);
	}
	winner = Text(winnerTeam + " team won", winner.center, winner.height, winner.maxWidth);
	winner.setColor(teamColor);

	//top killer
	int mostKills = 0;
	std::string topKillerName = "elpaz";
	for (Tank& player : world->players)
	{
		if (player.killCount > mostKills)
		{
			mostKills = player.killCount;
			topKillerName = player.name;
		}
	}
	topKiller = Text("MVP " + topKillerName + ": " + std::to_string(mostKills), topKiller.center, topKiller.height, topKiller.maxWidth);
	topKiller.setColor(teamColor);
}
