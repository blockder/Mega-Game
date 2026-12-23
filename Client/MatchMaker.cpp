#include"MatchMaker.h"
#include"Lobby.h"

MatchMaker::MatchMaker(Lobby* lobby, int screenWidth, int screenHeight) : Page(lobby, screenWidth, screenHeight)
{
	createButtons();
	myId = -1;
	background = Square(glm::vec3(0), 1, 1, "Textures/mmbackground.png");
	
}

void MatchMaker::update(GLFWwindow* window, float time)
{
	listen();

	glfwSetCursor(window, NULL);

	//ready button
	if (buttons[0]->clicked(window, screenWidth, screenHeight))
	{
		buttons[0]->lock();
		buttons[1]->lock();
	}
	//back button
	buttons[1]->clicked(window, screenWidth, screenHeight);
	
	//player pool 
	playerPool.click(window, screenWidth, screenHeight);
}

void MatchMaker::draw(Shader& render3d, Shader& render2d)
{
	//draw background
	background.draw(render2d, aspectRatio);
	
	//draw general buttons
	for (std::unique_ptr<Button>& button : buttons)
		button->draw(render2d, aspectRatio);

}

void MatchMaker::createButtons()
{
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0.8, -0.6, 0), 0.15, 0.1, "Textures/button.png"), "ready", 0.05f, 0.15,
		[this]() {
			Message startGame("ready");
			startGame.addSimple(myId);
			lobby->client->addEvent(startGame, false); }));
	buttons.push_back(std::make_unique<TextButton>(Square(glm::vec3(0.8, -0.85, 0), 0.1, 0.1, "Textures/button.png"), "back", 0.05f, 0.1,
		[this]() {
			lobby->currentPage = 0;
			playerPool.buttons.clear();
			buttons.erase(buttons.begin() + 2, buttons.end());
			Message disconnect("disconnect");
			disconnect.addSimple(myId);
			lobby->client->addEvent(disconnect, false); }));

}

void MatchMaker::addPlayerPool(int playerId, std::string playername)
{
	//check if player exist
	/*for (std::unique_ptr<Button>& player : buttons)
	{
		if (player->id == playerId)
			return;
	}*/
	
	float y = 0.6f - int(playerPool.buttons.size()) * 0.15f ;
	
	TextButton player(Square(glm::vec3(0.8, y, 0), 0.15, 0.05, "textures/button.png"), playername, 0.04, 0.15,
		[this, playerId]() {
		Message pick("select player");
		pick.addSimple(playerId);
		lobby->client->addEvent(pick, false);
		playerPool.lockAll();
		});
	player.id = playerId;
	if (playerPool.buttons.empty()) player.enableEffect = false;
	player.lock();
	buttons.push_back(std::make_unique<TextButton>(player));
	playerPool.add(buttons.back());

}

void MatchMaker::removePlayerPool(int playerId)
{
	bool moveUp = false;
	for (int i = 0; i < playerPool.buttons.size(); i++)
	{
		TextButton* tb = (TextButton*)playerPool.buttons[i];
		if (moveUp)
		{
			tb->setPos(tb->square.center.x, tb->square.center.y + 0.15);
			continue;
		}
		if (tb->id == playerId)
		{
			playerPool.buttons.erase(playerPool.buttons.begin() + i);
			i--;
			moveUp = true;

		}
	}

	//delete button
	for (int i = 0; i < buttons.size(); i++)
	{
		if (buttons[i]->id == playerId)
		{
			buttons.erase(buttons.begin() + i);
			break;
		}
	}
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
		lobby->client->returnACK(messageId);
		if (lobby->client->isProcessed(messageId))
			continue;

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
		if (header == "disconnect")
		{
			int id = event.readSimple<int>();
			removePlayerPool(id);
		}
		if (header == "add team")
		{
			int playerId = event.readSimple<int>();
			Packet::Team team = event.readSimple<Packet::Team>();
			addTeam(playerId, team);
		}
		if (header == "choose player")
		{
			playerPool.unlockAll();
		}
		if (header == "start game")
		{
			int mapId = event.readSimple<int>();
			lobby->session->mapId = mapId;
			lobby->exit();
		}
	}
}

void MatchMaker::addTeam(int playerId, Packet::Team team)
{
	TextButton* player = nullptr;

	//remove player button from palyer pool
	bool moveUp = false;
	for (int i = 0; i < playerPool.buttons.size(); i++)
	{
		TextButton* tb = (TextButton*)playerPool.buttons[i];
		if (moveUp)
		{
			tb->setPos(tb->square.center.x, tb->square.center.y + 0.15);
			continue;
		}
		if (tb->id == playerId)
		{
			player = tb;
			playerPool.buttons.erase(playerPool.buttons.begin() + i);
			i--;
			moveUp = true;
		}
	}


	//add team red
	if (team == Packet::Team::red)
	{
		float y =  0.6f - redTeam.buttons.size() * 0.15f;
		player->setPos(-0.7, y);
		redTeam.add(player);
	}

	//add team blue
	else if (team == Packet::Team::blue)
	{
		float y = 0.6f - blueTeam.buttons.size() * 0.15f;
		player->setPos(0.1, y);
		blueTeam.add(player);
	}

	//update session team
	if (playerId == myId)
		lobby->session->team = team;
}
