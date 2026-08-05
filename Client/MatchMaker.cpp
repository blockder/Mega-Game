#include"MatchMaker.h"
#include"Lobby.h"

MatchMaker::MatchMaker(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	createButtons();
	myId = -1;

	
}

void MatchMaker::update(GLFWwindow* window, float time)
{
	listen();

	glfwSetCursor(window, NULL);

	for (Button& button : buttons)
	{
		if (button.clicked(window, screenWidth, screenHeight))
		{
			button.onClick();
			if (button.lockGroup == 1)
				button.lock();
		}
	}

	//player pool 
	for (TextButton& player : playerPool)
	{
		if (player.clicked(window, screenWidth, screenHeight))
		{
			player.onClick();
			for (TextButton& button : playerPool)
				player.lock();
			break;
		}
	}
}

void MatchMaker::draw(Shader& render3d, Shader& render2d)
{
	//draw general buttons
	for (Button& button : buttons)
		button.draw(render2d);

	//draw player pool
	for (TextButton& player : playerPool)
		player.draw(render2d);

	//draw red team
	for (Button& player : redTeam)
		player.draw(render2d);

	//draw blue team
	for (Button& player : blueTeam)
		player.draw(render2d);
}

void MatchMaker::createButtons()
{
	buttons.push_back(Button(Square(glm::vec3(0.8, -0.8, 0), 0.1, 0.1, "Textures/red_flag.png"),
		[this]() {
			Message startGame("ready");
			startGame.addSimple(myId);
			lobby->client->addEvent(startGame, false); }));
	buttons.back().lockGroup = 1;

}

void MatchMaker::addPlayerPool(int playerId, std::string playername)
{
	float y = 0.8f - int(playerPool.size()) * 0.15f ;
	
	TextButton player(Square(glm::vec3(0.7, y, 0), 0.15, 0.05, "textures/button.png"), playername, [this, playerId]() {
		Message pick("select player");
		pick.addSimple(playerId);
		lobby->client->addEvent(pick, false);
		});
	player.lock();
	player.id = playerId;
	playerPool.push_back(player);
}

void MatchMaker::listen()
{
	//get messages
	std::vector<Message> megaMessages = lobby->client->getRequests();
	for (Message& megaMessage : megaMessages)
	{
		std::string type = megaMessage.read();
		if (type == "event")
		{
			handleEvent(megaMessage);
			continue;
		}
		if (type == "update")
		{
			continue;
		}
		std::cout << "undefined message type :" << type << std::endl;
	}
}

void MatchMaker::handleEvent(Message events)
{
	while (events.length > 0)
	{
		Message event = events.readMessage();
		int messageId = event.readSimple<int>();

		std::string header = event.read();
		if (header == "add player pool")
		{
			int playerId = event.readSimple<int>();
			std::string playername = event.read();
			addPlayerPool(playerId, playername);
		}
		if (header == "my id")
		{
			int id = event.readSimple<int>();
			myId = id;
		}
		if (header == "add team")
		{
			int playerId = event.readSimple<int>();
			Packet::Team team = event.readSimple<Packet::Team>();
			addTeam(playerId, team);
		}
		if (header == "choose player")
		{
			for (TextButton& player : playerPool)
				player.unLock();
		}
		if (header == "start game")
		{
			lobby->exit();
		}
	}
}

void MatchMaker::addTeam(int playerId, Packet::Team team)
{
	TextButton player;

	//remove player button from palyer pool
	bool moveUp = false;
	for (int i = 0; i < playerPool.size(); i++)
	{
		if (moveUp)
		{
			playerPool[i].setPos(playerPool[i].square.center.x, playerPool[i].square.center.y + 0.15);
			continue;
		}
		if (playerPool[i].id == playerId)
		{
			player = playerPool[i];
			playerPool.erase(playerPool.begin() + i);
			i--;
			moveUp = true;
		}
	}

	//add team red
	if (team == Packet::Team::red)
	{
		float y =  0.8f - redTeam.size() * 0.15f;
		player.setPos(-0.4, y);
		redTeam.push_back(player);
	}

	//add team blue
	if (team == Packet::Team::blue)
	{
		float y = 0.8f - blueTeam.size() * 0.15f;
		player.setPos(0.4, y);
		blueTeam.push_back(player);
	}

	//update session team
	if (playerId == myId)
		lobby->session->team = team;
}
