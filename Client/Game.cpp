#include "Game.h"
#include"Tank.h"
#include"Collision.h"
#include"Text.h"

Game::Game(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight, Session& session)
{
	this->window = window;
	this->client = &client;
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	this->session = &session;
}



void Game::start()
{
	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//create camera
	camera = Camera(screenWidth, screenHeight);
	camera.location.z = 2.0f;

	//create world
	world = World(chunkSize);
	world.tab = Tab(&world);
	world.players.reserve(20);

	//create player
	world.players.emplace_back(session->username, glm::vec3(0, 3, 0), world.getBase(session->baseName), world.getGun(session->gunName), -1, true, session->team);
	world.players[0].hpBar = Bar(glm::vec2(0, -0.8), 0.8, 0.04, glm::vec3(1, 0, 0));
	world.players[0].ammoBar = Bar(glm::vec2(0, -0.9), 0.8, 0.04, glm::vec3(0, 1, 0));
	world.tab.updatePlayerlist();

	//send player to server
	world.players[0].sendTank(*client);

	//load map
	world.loadMap("Models/testerMap.obj", "Models/mapTransform.json", "Models/testerMap.mtl");


}

int Game::enter()
{
	//on enter
	start();

	//load shaders
	Shader render2d("Shaders/render2d.vert", "Shaders/render2d.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");
	Shader effect3d("Shaders/effect3d.vert", "Shaders/effect3d.frag");

	
	//game loop
	double currentTime = 0, prevFrame = 0, prevTick = 0, lastSec = 0;
	int fpsCounter = 0;
	while (!glfwWindowShouldClose(window) && session->mode == 1)
	{
		currentTime = glfwGetTime();

		//fps counter
		if (currentTime - lastSec > 1.0)
		{
			lastSec = currentTime;
			std::string title = "OPENGL FPS:" + std::to_string(fpsCounter);
			glfwSetWindowTitle(window, title.c_str());
			fpsCounter = 0;
		}

		//game tick
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick(1.0 / TPS);
		}

		//frame tick
		if (currentTime - prevFrame > 1.0 / FPS)
		{
			prevFrame = currentTime;
			fpsCounter++;
			frameTick(1.0 / FPS);
			draw(render3d, render2d, effect3d);
		}

		glfwPollEvents();
	}
	
	
	return 0;

}

void Game::gameTick(float time)
{
	listen();

	Tank& player = world.players[0];

	//send player movement
	player.sendMovement(*client);

	//death progression
	if (player.health > 0)
	{
		player.fire(*client, window);
	}
	

	for (Tank& worldPlayer : world.players)
	{
		if (worldPlayer.health == 0)
			worldPlayer.deathAnimation.deathProgression();
	}

	//send messages to server
	client->sendEvents();
	client->sendUpdates();
}

void Game::frameTick(float time)
{
	Tank& player = world.players[0];

	player.movement(window, time);


	//gravity
	player.physics.addForce(glm::vec3(0, -1, 0) * 10.0f / player.physics.inverseMass);



	//integrate players
	player.physics.integrate(time);


	//collision detection
	Sphere playerBoundingBox(player.physics.center, player.base.collider.hitbox.getRadious());
	std::vector<int> chunkList = world.chunks.getData(playerBoundingBox);
	for (int& i : chunkList)
	{
		bool collideBase = Collision::inside(&player.physics, player.base.collider.hitbox, nullptr, world.collisionMap[i]);
		//bool collideTop = Collision::inside(&player.physics, player.gun->collider.hitbox, nullptr, world.collisionMap[i]);
		if (collideBase)
			player.base.onGround = true;
	}


	if (player.health > 0)
	{
		player.gun->reloadAnimation(player.ammoBar, (float)FPS / TPS);

		//collision between players
		for (int i=1; i< world.players.size(); i++)
		{
			if (world.players[i].health == 0)
				continue;

			bool collide = Collision::inside(player.physics, world.players[i].physics);
			if (collide)
				player.base.onGround = true;
		}
	}
	else
	{
		// player respawn
		player.deathAnimation.respawn(*client, camera, (float)FPS / TPS, glm::vec3(0, 3, 0));

	} 


	//other players
	for (Tank& otherPlayer : world.players)
	{
		otherPlayer.interpolate((float)TPS / FPS);

		if (otherPlayer.health == 0)
		{
			//other death animation
			otherPlayer.deathAnimation.deathAnimation((float)FPS / TPS);
		}
	} 



	//update team flags
	world.updateFlags();

	//collision resolution
	Collision::applyCollision();

	camera.move(player);
}

void Game::draw(Shader& render3d, Shader& render2d, Shader& effect3d)
{
	// Clean the back buffer and assign the new color to it
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	
	//draw map
	for (Model& model : world.map)
	{
		model.draw(render3d, camera);
	}

	//draw bars
	world.players[0].hpBar.draw(render2d);
	world.players[0].ammoBar.draw(render2d);

	//draw all players
	for (Tank& player : world.players)
	{
		player.draw(render3d, effect3d, camera);
		if(player.health > 0 && player.id != world.myId)
			player.nameTag.draw(effect3d, camera);
	}

	world.red.draw(effect3d, camera);
	world.blue.draw(effect3d, camera);

	if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS)
		world.tab.draw(render2d);
	

	// display what was drawn
	glfwSwapBuffers(window);
}


void Game::listen()
{
	std::vector<Message> megaMessages = client->getRequests();
	for (Message& megaMessage : megaMessages)
	{
		std::string type = megaMessage.read();
		if (type == "event")
		{
			handleEvents(megaMessage);
			continue;
		}
		if (type == "update")
		{
			handleUpdates(megaMessage);
			continue;
		}
		std::cout << "undefined message type :" << type << std::endl;
	}
}

void Game::handleEvents(Message& events)
{
	while (events.length > 0)
	{
		Message event = events.readMessage();
		int messageId = event.readSimple<int>();

		std::string header = event.read();
		if (header == "player")
		{
			int playerId = event.readSimple<int>();
			header = event.read();
			if (header == "new player")
			{
				//check if player exists already
				Tank& p = world.getPlayer(playerId);
				if (p.id != world.myId)
					continue;

				std::string name = event.read();
				glm::vec3 pos = event.readSimple<glm::vec3>();
				std::string baseName = event.read();
				std::string topName = event.read();
				Packet::Team team = event.readSimple<Packet::Team>();
				int health = event.readSimple<int>();

				
				//create player
				world.players.emplace_back(name, pos, world.getBase(baseName), world.getGun(topName), playerId, false, team);
				world.players.back().health = health;
				world.tab.updatePlayerlist();
			}
			if (header == "myId")
			{
				world.myId = playerId;
				world.players[0].id = playerId;
			}
			if (header == "disconnect")
			{
				for (int i = 0; i < world.players.size(); i++)
				{
					if (world.players[i].id == playerId)
					{
						world.players.erase(world.players.begin() + i);
						world.tab.updatePlayerlist();
						break;
					}
				}
			}
			if (header == "fire")
			{
				world.getPlayer(playerId).gun->startAnimation();
			}
		} 
		if (header == "flag")
		{
			Packet::Flag flag = event.readSimple<Packet::Flag>();
			if (flag.team == Packet::Team::red)
			{
				world.red.teamScore = flag.teamScore;
				world.red.holder = flag.holder;
				world.red.stolen = flag.stolen;
				if (!flag.stolen)
				{
					world.red.hitbox.center = flag.pos;
					world.red.model.center = flag.pos;
					world.tab.updateScore();
				}
			}
			if (flag.team == Packet::Team::blue)
			{
				world.blue.teamScore = flag.teamScore;
				world.blue.holder = flag.holder;
				world.blue.stolen = flag.stolen;
				if (!flag.stolen)
				{
					world.blue.hitbox.center = flag.pos;
					world.blue.model.center = flag.pos;
					world.tab.updateScore();
				}
			}
			continue;
		}
		if (header == "game over")
		{
			exit();
		}
	}
}

void Game::handleUpdates(Message& updates)
{
	while (updates.length > 0)
	{
		Message update = updates.readMessage();
		std::string header = update.read();

		if (header == "player")
		{
			int id = update.readSimple<int>();

			header = update.read();
			if (header == "movement")
			{
				//read message
				Packet::BodyState bodyState = update.readSimple<Packet::BodyState>();
				Quaternion topRotation = update.readSimple<Quaternion>();

				//check if it's main player
				Tank& player = world.getPlayer(id);
				if (player.id == world.myId)
					continue;

				player.tsPos = Interpolator(player.physics.center, bodyState.position);
				player.tsRot = Interpolator(player.physics.rotation, bodyState.rotation);
				player.tsTopRot = Interpolator(player.gun->model.rotation, topRotation);

				player.physics.velocity = bodyState.velocity;
				player.physics.angularVelocity = bodyState.angularVelocity;
			}
			if (header == "health")
			{
				float health = update.readSimple<float>();
				Tank& player = world.getPlayer(id);
				player.health = health;
				player.hpBar.setProgress(player.health / player.base.maxHealth);
				if (player.health == player.base.maxHealth)
					player.deathAnimation.respawn();

			}
			continue;
		}
	}
}

void Game::exit()
{
	session->mode = 0;
}