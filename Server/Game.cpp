#include"Game.h"

Game::Game(Network::Server* server, Session& session)
{
	this->server = server;
	this->session = &session;
}

void Game::enter()
{
	//create world
	world = World(10, server, session->mapId);
	world.loadMap();
	std::cout << "loaded map" << std::endl;


	//game loop
	double currentTime = 0, prevTick = 0;
	while (session->mode == 1)
	{
		currentTime = glfwGetTime();
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick();
		}
	}
}
void Game::gameTick()
{
	listen();

	world.sendPlayerMovement();
	world.updatePlayers();
	world.sendFlags();
	world.updateLandmines();


	//check to finish game
	finishGame();

	server->sendEvents(false);
	server->sendUpdates();
	server->sendPinnedMessages();
}

void Game::listen()
{
	Message megaMessage;
	int client;
	while (server->getRequest(megaMessage, client))
	{
		std::string type = megaMessage.read();
		if (type == "event")
		{
			handleEvents(megaMessage, client);
			continue;
		}
		if (type == "update")
		{
			handleUpdates(megaMessage, client);
			continue;
		}
		std::cout << "undefined message type :" << type << std::endl;
	}
}

void Game::handleEvents(Message& events, int client)
{
	while (events.length > 0)
	{
		Message event = events.readMessage();
		int messageId = event.readSimple<int>();
		

		std::string header = event.read();
		if (header == "ACK")
		{
			int ackId = event.readSimple<int>();
			server->unPinMessage(ackId, client);
		}
		if (header == "player")
		{
			int playerId = event.readSimple<int>();
			header = event.read();
			if (header == "new player")
			{
				//read message
				Packet::Hitbox baseHitboxP = event.readSimple<Packet::Hitbox>();
				Packet::Hitbox topHitboxP = event.readSimple<Packet::Hitbox>();
				std::string name = event.read();
				glm::vec3 center = event.readSimple<glm::vec3>();
				std::string baseName = event.read();
				std::string topName = event.read();
				Packet::Team team = event.readSimple<Packet::Team>();
				float health = event.readSimple<float>();
				glm::vec3 tankColor = event.readSimple<glm::vec3>();

				//create new player
				Mesh baseHitbox = Mesh(baseHitboxP.position, baseHitboxP.width, baseHitboxP.height, baseHitboxP.depth);
				Mesh topHitbox = Mesh(topHitboxP.position, topHitboxP.width, topHitboxP.height, topHitboxP.depth);
				world.playerlist.push_back(Player(client, center, baseHitbox, topHitbox, name, baseName, topName, team, health, tankColor));
				int newPlayerId = world.playerlist.back().id;


				std::cout << name << " " << newPlayerId << " logged in" << std::endl;

				//send new player to all clients
				Message newPlayer = world.playerlist.back().sendPlayer();
				server->addEvent(newPlayer, client, Network::ALL, false);
				

				//send all online players to new player
				for (int i = 0; i < world.playerlist.size() - 1; i++)
				{
					Player& player = world.playerlist[i];
					Message oldPlayer = player.sendPlayer();
					server->addEvent(oldPlayer, client, Network::ONE, false);
					
				}

				//send id to new player
				Message output3("player");
				output3.addSimple(newPlayerId);
				output3.add("myId");
				server->addEvent(output3, client, Network::ONE, false);

				//send flags to new player
				world.red.sendFlag(*server);
				world.blue.sendFlag(*server);

			}
			if (header == "disconnect")
			{
				int id = 0;
				//delete player
				for (int i = 0; i < world.playerlist.size(); i++)
				{
					if (world.playerlist[i].client == client)
					{
						id = world.playerlist[i].id;
						world.playerlist.erase(world.playerlist.begin() + i);
						break;
					}
				}
				server->DisconnectClient(client);

				//send all players to delete player
				Message output("player");
				output.addSimple(id);
				output.add("disconnect");
				server->addEvent(output, client, Network::ALL, false);
			}
			if (header == "health")
			{
				float health = event.readSimple<float>();
				Player& player = world.getPlayer(playerId);

				//update player health
				player.health = health;

				//send update to everyone
				Message output("player");
				output.addSimple(playerId);
				output.add("health");
				output.addSimple(health);
				server->addEvent(output, player.client, Network::ALL, true);
			}
			continue;
		}
		if (header == "bullet")
		{
			//read message
			Packet::Bullet bullet = event.readSimple<Packet::Bullet>();
			Player& shooter = world.getPlayer(bullet.playerId);

			//tell everyone player shot
			Message playerShot("player");
			playerShot.addSimple(bullet.playerId);
			playerShot.add("fire");
			server->addEvent(playerShot, shooter.client, Network::ALL, false);

			
			//check if hit player
			int playerId;
			float playerDis;
			if (world.hitPlayer(bullet.playerId, bullet.loc, bullet.direction, playerId, playerDis))
			{
				if (bullet.damage > 0)
				{
					//check if hit a block
					float blockDis;
					if (world.hitMap(bullet.loc, bullet.direction, blockDis, 10) && blockDis < playerDis)
						continue;
				}
				else
					bullet.damage *= -1;

				world.damagePlayer(bullet.playerId, playerId, bullet.damage);
			}
			continue;
		}
		if (header == "fire")
		{
			//read message
			int shooterId = event.readSimple<int>();
			bool fireOn = event.readSimple<bool>();
			std::vector<int> playerIds = event.readVector<int>();
			float damage = event.readSimple<float>();

			//animation message
			Message fire("fireGun");
			fire.addSimple(shooterId);
			fire.addSimple(fireOn);
			server->addEvent(fire, client, Network::ALL, false);

			if (!fireOn)
				continue;

			//damage players
			for (int id : playerIds)
			{
				Player& player = world.getPlayer(id);
				if (player.fireCooldown.time > 0)
					continue;

				player.fireCooldown.reset();
				world.damagePlayer(shooterId, id, damage);
			}
		}
	}
}

void Game::handleUpdates(Message& updates, int client)
{
	while (updates.length > 0)
	{
		Message update = updates.readMessage();
		std::string header = update.read();

		if (header == "player")
		{
			//get player
			int id = update.readSimple<int>();


			header = update.read();
			if (header == "movement")
			{
				Player& player = world.getPlayer(id);
				Packet::BodyState bodyState = update.readSimple<Packet::BodyState>();
				Quaternion topRotation = update.readSimple<Quaternion>();
				glm::vec3 topHitboxCenter = update.readSimple<glm::vec3>();
				glm::vec3 baseHitboxCenter = update.readSimple<glm::vec3>();

			

				//update player
				player.pos = bodyState.position;
				player.damageHitbox.center = (topHitboxCenter + baseHitboxCenter) * 0.5f;
				player.baseHitbox.center = baseHitboxCenter;
				player.topHitbox.center = topHitboxCenter;
				player.baseHitbox.rotation = bodyState.rotation;
				player.topHitbox.rotation = bodyState.rotation;
				player.damageHitbox.rotation = bodyState.rotation;
				player.gunRotation = topRotation;
				player.velocity = bodyState.velocity;
				player.angularVelocity = bodyState.angularVelocity;

			}
		}
		if (header == "create landmine")
		{
			//read message
			int playerId = update.readSimple<int>();
			Packet::Team team = update.readSimple<Packet::Team>();
			glm::vec3 pos = update.readSimple<glm::vec3>();

			//create landmine
			Landmine landmine(pos, playerId, team);
			world.landmines.push_back(landmine);


			//send to players
			Message output("create landmine");
			output.addSimple(landmine.id);
			output.addSimple(team);
			output.addSimple(pos);
			server->addUpdate(output, -1, Network::ALL);

		}
		if (header == "chat")
		{
			//read
			std::string name = update.read();
			glm::vec3 color = update.readSimple<glm::vec3>();
			std::string message = update.read();

			world.sendChatMessage(message, name, color);
		}
	}
}

void Game::finishGame()
{
	if (world.blue.teamScore < 3 && world.red.teamScore < 3)
		return;
	Message gameOver("game over");
	server->addEvent(gameOver, -1, Network::ALL, false);
	exit();
}



void Game::exit()
{
	this->session->mode = 0;
}