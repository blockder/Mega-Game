#include"Tab.h"
#include"World.h"
#include"EngineMath.h"

Tab::Tab(World* world)
{
	this->world = world;

	//background
	background = Square(glm::vec3(0,0.5,0), 0.5, 0.5, "Textures/blank.png");
	background.setColor(glm::vec3(0));
	background.setOpacity(0.5);

	//score
	redScore = Text("0", glm::vec3(-0.25,0,0), 0.1, 0);
	blueScore = Text("0", glm::vec3(0.25,0,0), 0.1, 0);
	updateSize();

	//kills
	kills = Text("kills: " + std::to_string(0), glm::vec3(0,0,0), 0.05, 0);
}

void Tab::updatePlayerlist()
{
	redTeam.clear();
	blueTeam.clear();

	for (int i = 0; i < world->players.size(); i++)
	{
		Tank& player = world->players[i];
		if (player.team == Packet::Team::red)
		{
			float y = 0.9 - int(redTeam.size()) * 0.1f;
			redTeam.push_back(Text(player.name, glm::vec3(redScore.center.x, y, 0), 0.05, 0));
			redTeam.back().setColor(glm::vec3(1, 0, 0));
		}
		if (player.team == Packet::Team::blue)
		{
			float y = 0.9 - int(blueTeam.size()) * 0.1f;
			blueTeam.push_back(Text(player.name, glm::vec3(blueScore.center.x, y, 0), 0.05, 0));
			blueTeam.back().setColor(glm::vec3(0, 0, 1));
		}
	}

	updateSize();
}



void Tab::updateScore()
{
	redScore = Text(std::to_string(world->red.teamScore), redScore.center, redScore.height, redScore.maxWidth);
	blueScore = Text(std::to_string(world->blue.teamScore), blueScore.center, blueScore.height, blueScore.maxWidth);
}

void Tab::draw(Shader& shaderProgram, float aspectRatio)
{
	//background
	background.draw(shaderProgram, aspectRatio);

	//player list
	for (Text& player : blueTeam)
		player.draw(shaderProgram, aspectRatio);
	for (Text& player : redTeam)
		player.draw(shaderProgram, aspectRatio);
	

	//score
	redScore.draw(shaderProgram, aspectRatio);
	blueScore.draw(shaderProgram, aspectRatio);

	//kills
	kills.draw(shaderProgram, aspectRatio);
}

void Tab::updateSize()
{
	//update background 
	float height = glm::max((int)redTeam.size(), (int)blueTeam.size()) * 0.05f + redScore.height + kills.height + 0.1f;
	background.setScale(background.width, height);
	background.center.y = 1 - height;

	//update score
	redScore.setPos(glm::vec3(redScore.center.x, 1 - 2 * height + redScore.height + kills.height + 0.05f, 0));
	blueScore.setPos(glm::vec3(blueScore.center.x, 1 - 2 * height + blueScore.height + kills.height + 0.05f, 0));

	//update kills
	kills.setPos(glm::vec3(kills.center.x, 1 - 2 * height + kills.height , 0));

}
void Tab::updateKills()
{
	unsigned int killCount = world->getPlayer(world->myId).killCount;
	kills = Text("kills: " + std::to_string(killCount), kills.center, kills.height, kills.maxWidth);
}
