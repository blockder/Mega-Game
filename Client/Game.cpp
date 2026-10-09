#include "Game.h"
#include"Tank.h"
#include"Collision.h"
#include"Text.h"
#include"EngineMath.h"
#include<chrono>
#include"FlameGun.h"
#include"Lazer.h"
#include"Sound.h"
#include"Input.h"
#include"MyCompiler.h"

Game::Game(GLFWwindow* window, Network::Client& client, int screenWidth, int screenHeight, Session& session)
{
	this->window = window;
	this->client = &client;
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	aspectRatio = float(screenWidth) / screenHeight;
	this->session = &session;
}



void Game::start()
{
	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glStencilMask(0xFF);
	glStencilOp(GL_KEEP, GL_REPLACE, GL_REPLACE);
	glStencilFunc(GL_ALWAYS, 1, 0x00);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//glEnable(GL_FRAMEBUFFER_SRGB);

	//draw loading screen
	drawLoadingScreen();

	//create camera
	camera = Camera(screenWidth, screenHeight);
	camera.location.z = 120.0f;

	//create world
	world = World(chunkSize, aspectRatio, session->mapId);


	//create player
	world.players.emplace_back(session->user.username, world.getBase(session->user.baseName), world.getGun(session->user.gunName), -1, true, 
		world.getFlag(session->team), session->user.tankColor);


	//send player to server
	world.players[0].sendTank(*client);

	//create UI
	menu = UI(*this);
	menu.shop.createButtons(world.players[0], menu);

	
	//reset gun
	world.players[0].gun->reset(menu.ammoBar);



	//load map
	world.loadMap();



}

int Game::enter()
{
	//on enter
	start();

	
	

	//load shaders
	Shader render2d("Shaders/render2d.vert", "Shaders/render2d.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");
	Shader effect3d("Shaders/effect3d.vert", "Shaders/effect3d.frag");
	Shader cubemap("Shaders/cubeMap.vert", "Shaders/cubeMap.frag");
	Shader partical("Shaders/partical.vert", "Shaders/partical.frag");

	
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
			draw(render3d, render2d, effect3d, cubemap, partical);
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
	if (player.health > 0 && !menu.chat.writeMode)
	{
		player.fire(*this);
	}
	
	


	for (Tank& worldPlayer : world.players)
	{
		if (worldPlayer.health == 0)
			worldPlayer.deathAnimation.deathProgression(*client, menu, worldPlayer.id==world.myId);
	}

	//UI
	menu.chat.update(window, *client, player);
	Input::character = 0;
	Input::scroll = 0;

	//send messages to server
	client->sendEvents();
	client->sendUpdates();

	//finish game
	if (menu.victorydance.active)
		menu.victorydance.danceAnimation(*this);
}
void Game::frameTick(float time)
{
	Tank& player = world.players[0];
	
	
	player.movement(*this, time);
	player.setCenter(player.physics.center);

	if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
	{
		player.setCenter(player.physics.center + glm::vec3(0, 5, 0));
		player.physics.velocity = glm::vec3(0);
		player.physics.angularVelocity = glm::vec3(0);
		player.setRotation(Quaternion());
	}

	//gravity
	player.physics.addForce(glm::vec3(0, -1, 0) * 10.0f / player.physics.inverseMass);
	
	

	//integrate players
	player.physics.integrate(time);
	
	for (Tank& otherPlayer : world.players)
	{
		otherPlayer.interpolate((float)TPS / FPS);
		if (otherPlayer.health > 0)
			otherPlayer.gun->Animation(menu.ammoBar, (float)FPS / TPS);

		if (otherPlayer.health == 0)
		{
			//other death animation
			otherPlayer.deathAnimation.deathAnimation((float)FPS / TPS);
		}
	} 
	

	//collision detection
	Sphere playerBoundingBox(player.physics.center, player.base.collider.hitbox.getRadious() + 0.5f);
	std::vector<int> chunkList = world.chunks.getData(playerBoundingBox);
	for (int& i : chunkList)
	{
		bool collideBase = Collision::inside(&player.physics, player.base.collider.hitbox, nullptr, world.collisionMap[i], true, 0.5, 0);
		//bool collideTop = Collision::inside(&player.physics, player.gun->collider.hitbox, nullptr, world.collisionMap[i]);
		
	}
	


	if (player.health > 0)
	{

		//collision between players
		for (int i=1; i< world.players.size(); i++)
		{
			if (world.players[i].health == 0)
				continue;

			bool collide = Collision::inside(player.physics, world.players[i].physics);
	
		}
	}
	else
	{
		// player respawn
		player.deathAnimation.respawnAnimation(camera, (float)FPS / TPS);

	} 

	

	

	//update team flags
	world.updateFlags();

	//collision resolution
	Collision::applyCollision();
	
	player.setCenter(player.physics.center);


	camera.move(player, world);
	//camera.move(window);
	camera.updateState();

	//update listener position
	alListener3f(AL_POSITION, camera.location.x, camera.location.y, camera.location.z);

	//UI
	if(player.health > 0 && !menu.chat.writeMode)
	menu.shop.update(window, screenWidth, screenHeight);
	menu.hpBar.setProgress(player.health / player.base.maxHealth);
	
	
	
}

void Game::draw(Shader& render3d, Shader& render2d, Shader& effect3d, Shader& cubemap, Shader& partical)
{
	// Clean buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	//full objects**
	world.drawMap(render3d, cubemap, camera);
	world.drawFlags(effect3d, camera);

	
	//draw all players
	bool xrayMode = world.players[0].xrayMode();
	glEnable(GL_STENCIL_TEST);
	for (Tank& player : world.players)
	{
		
		player.draw(render3d, camera);
		player.drawOutline(effect3d, camera, !xrayMode);

		if(player.health > 0 && player.id != world.myId)
			player.nameTag.draw(effect3d, camera);

	}
	glDisable(GL_STENCIL_TEST);

	
	//draw UI
	menu.draw(render2d, aspectRatio, window);

	//transparent objects**
	glDepthMask(GL_FALSE);

	//draw gun animation
	for (Tank& player : world.players)
	{
		if(player.health > 0)
		player.gun->drawAnimation(effect3d, render2d, partical, camera);
	}


	glDepthMask(GL_TRUE);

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
				std::string baseName = event.read();
				std::string topName = event.read();
				Packet::Team team = event.readSimple<Packet::Team>();
				int health = event.readSimple<int>();
				glm::vec3 tankColor = event.readSimple<glm::vec3>();

				
				//create player
				world.players.emplace_back(name, world.getBase(baseName), world.getGun(topName), playerId, false,
					world.getFlag(team), tankColor);
				world.players.back().health = health;
				menu.tab.updatePlayerlist();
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
						menu.tab.updatePlayerlist();
						break;
					}
				}
			}
			if (header == "fire")
			{
				Tank& shooter = world.getPlayer(playerId);
				shooter.gun->startAnimation();

				//lazer
				if (shooter.gun->type == GunType::lazer)
				{
					Lazer* lazer = (Lazer*)shooter.gun.get();
					lazer->setLength(world);
				}

			}
			if (header == "add kill")
			{
				world.getPlayer(playerId).killCount++;
				if (playerId == world.myId)
				{
					menu.updateKills(world);
					camera.shake();
					menu.shop.addCoins(7);
					world.killSound.play();
							
				}
			}
			if (header == "health")
			{
				float health = event.readSimple<float>();
				Tank& player = world.getPlayer(playerId);
				player.health = health;
				if (player.health == player.base.maxHealth)
				{
					player.deathAnimation.respawn();
				}
				
				client->returnACK(messageId);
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
					menu.tab.updateScore();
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
					menu.tab.updateScore();
				}
			}
			continue;
		}
		if (header == "game over")
		{
			menu.victorydance.startAnimation();
		}
		if (header == "fireGun")
		{
			int shooterId = event.readSimple<int>();
			bool fireOn = event.readSimple<bool>();
			Tank& shooter = world.getPlayer(shooterId);
			if (shooter.gun->type == GunType::flame)
			{
				FlameGun* flameGun = (FlameGun*)shooter.gun.get();
				flameGun->animationOn = fireOn;
			}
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
				Quaternion gunRot = update.readSimple<Quaternion>();

				//check if it's main player
				Tank& player = world.getPlayer(id);
				if (player.id == world.myId)
					continue;

				player.tsPos = Interpolator(player.physics.center, bodyState.position);
				player.tsRot = Interpolator(player.physics.rotation, bodyState.rotation);
				player.tsGunRot = Interpolator(player.gun->rotation, gunRot);

				player.physics.velocity = bodyState.velocity;
				player.physics.angularVelocity = bodyState.angularVelocity;
			}
			continue;
		}
		if (header == "add coins")
		{
			int addCoins = update.readSimple<int>();
			menu.shop.addCoins(addCoins);
		}
		if (header == "create landmine")
		{
			//read message
			int bombId = update.readSimple<int>();
			Packet::Team team = update.readSimple<Packet::Team>();
			glm::vec3 pos = update.readSimple<glm::vec3>();

			//create model
			Model bombModel = world.getModel("landmine");
			bombModel.center = pos;
			bombModel.scale *= 0.1f;
			if (team == Packet::Team::blue)
				bombModel.color = glm::vec3(0, 0, 1);
			else if (team == Packet::Team::red)
				bombModel.color = glm::vec3(1, 0, 0);

			//create landmine
			world.landmines.insert(std::pair<int, Model>(bombId, bombModel));
		}
		if (header == "explode landmine")
		{
			int bombId = update.readSimple<int>();
			int otherPlayerId = update.readSimple<int>();
			Tank& otherPlayer = world.getPlayer(otherPlayerId);

			glm::vec3 landminePos = world.landmines[bombId].center;

			//apply knockback to player
			otherPlayer.physics.applyImpulse(glm::vec3(0, 13, 0), landminePos);

			//play sound
			otherPlayer.deathAnimation.explosionSound.setPos(otherPlayer.physics.center);
			otherPlayer.deathAnimation.explosionSound.play();

			//erase landmine
			world.landmines.erase(bombId);


		}
		if (header == "chat")
		{
			std::string sender = update.read();
			glm::vec3 color = update.readSimple<glm::vec3>();
			std::string message = update.read();

			if (sender.size() > 0)
				menu.chat.addMessage(message, sender, color);
			else
				menu.chat.addMessage(message);
		}
		
	}
}

void Game::drawLoadingScreen()
{
	Shader render2d("Shaders/render2d.vert", "Shaders/render2d.frag");
	Square loadingBackground(glm::vec3(0), aspectRatio, 1, "Textures/button.png");

	// Clean buffers
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	loadingBackground.draw(render2d, aspectRatio);

	// display what was drawn
	glfwSwapBuffers(window);
}

void Game::exit()
{
	session->mode = 0;
}