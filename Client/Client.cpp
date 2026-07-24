#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include <iostream>
#include<glm/glm.hpp>
#include"Client.h"
#include"Mesh.h"
#include"Camera.h"
#include"RigidBody.h"
#include"Math.h"
#include"Collision.h"
#include"World.h"
#include"Tank.h"
#include"Model.h"
#include"Grid.h"
#include"Interpolator.h"
#include"Square.h"
#include"Flag.h"


//window settings
GLFWwindow* window;
int screenWidth = 800;
int screenHeight = 800;

//network settings
Network::Client client;

//game settings
int FPS = 60;
int TPS = 20;
float chunkSize = 1.0f;
Camera camera(screenWidth, screenHeight);
World world;




//functions
void gameTick(float time);
void frameTick(float time);
void draw(Shader& render3d, Shader& render2d, Shader& effect3d);
void listen();
void handleEvents(Message& events);
void handleUpdates(Message& updates);

int main()
{
	//initialize glfw
	glfwInit();
	//specify the version of opengl
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//tel opengl we are using only core profile
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//create a glfwWindow with size and name
	window = glfwCreateWindow(screenWidth, screenHeight, "openGl", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "falied to create window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	gladLoadGL();

	

	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	

	//initiate network
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	//connect to server
	//client.Connect("gifts-originally.gl.at.ply.gg:9041", 1);
	client.Connect("127.0.0.1:5555", 1);

	//world
	world = World(chunkSize);
	world.loadMap("Models/testerMap.obj", "Models/mapTransform.json", "Models/testerMap.mtl");

	
	
	//load shaders
	Shader render2d("Shaders/render2d.vert", "Shaders/render2d.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");
	Shader effect3d("Shaders/effect3d.vert", "Shaders/effect3d.frag");
	camera.location.z = 2.0f;
	
	//create player
	Hitbox playerHitbox(glm::vec3(0,3,0), 0.895, 0.895, 1.92, "Textures/blank.png");
	Tank player(playerHitbox, world.getBase("base1"), world.getGun("turret1"), 10.0, 0, true, Packet::Team::blue);
	player.hpBar = Bar(glm::vec2(0, -0.8), 0.8, 0.04, glm::vec3(1,0,0));
	player.ammoBar = Bar(glm::vec2(0, -0.9), 0.8, 0.04, glm::vec3(0,1,0));
	
	//send player to server
	player.sendTank(client);
	

	//player
	world.player = &player;

	


	//game loop
	double currentTime = 0, prevFrame = 0, prevTick = 0, lastSec = 0;
	int fpsCounter = 0;
	while (!glfwWindowShouldClose(window))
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
			gameTick(1.0/TPS);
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
	//disconnect client
	client.Disconnect();

	//close window, glfw, network
	glfwDestroyWindow(window);
	glfwTerminate();
	WSACleanup();
	return 0;
}

void gameTick(float time)
{
	listen();
	Tank& player = *world.player;

	//send player movement
	player.sendMovement(client);

	//death progression
	if (player.health > 0)
	{
		player.fire(client, window);
	}
	else
	{
		player.deathAnimation.deathProgression();
	}

	for (Tank& otherPlayer : world.players)
	{
		if (otherPlayer.health == 0)
			otherPlayer.deathAnimation.deathProgression();
	}

	//send messages to server
	client.sendEvents();
	client.sendUpdates();
}

void frameTick(float time)
{
	Tank& player = *world.player;

	player.movement(window, time);

	//gravity
	player.physics.addForce(glm::vec3(0, -1, 0) * 10.0f / player.physics.inverseMass);

	//integrate players
	player.physics.integrate(time);


	//collision detection
	Sphere playerBoundingBox(player.hitbox.center, player.hitbox.getRadious());
	std::vector<int> chunkList = world.chunks.getData(playerBoundingBox);
	for (int& i : chunkList)
	{
		bool collide = Collision::inside(player.physics, world.collisionMap[i]);
		if (collide)
			player.base.onGround = true;
	}


	if (player.health > 0)
	{
		player.gun->reloadAnimation(player.ammoBar, (float)FPS / TPS);

		//collision between players
		for (Tank& otherPlayer : world.players)
		{
			if (otherPlayer.health == 0)
				continue;

			bool collide = Collision::inside(player.physics, otherPlayer.physics);
			if (collide)
				player.base.onGround = true;
		}
	}
	else
	{
		player.deathAnimation.deathAnimation((float)FPS / TPS);
		player.deathAnimation.respawn(client, camera, (float)FPS/TPS, glm::vec3(0,3,0));

	}


	//other players
	for (Tank& otherPlayer : world.players)
	{
		otherPlayer.interpolate((float)TPS / FPS);

		if (otherPlayer.health == 0)
		{
			otherPlayer.deathAnimation.deathAnimation((float)FPS / TPS);
		}
	}

	

	//update team flags
	world.updateFlags();

	//collision resolution
	Collision::applyCollision();

	camera.move(player);
}

void draw(Shader& render3d, Shader& render2d, Shader& effect3d)
{
	// Clean the back buffer and assign the new color to it
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	
	//draw map
	for (Model& model : world.map)
	{
		model.draw(render3d, camera);
	}

	//draw player
	world.player->draw(render3d, effect3d, camera);
	world.player->hpBar.draw(render2d);
	world.player->ammoBar.draw(render2d);

	//draw all players
	for (Tank& player : world.players)
	{
		player.draw(render3d, effect3d, camera);
	}

	world.red.draw(effect3d, camera);
	world.blue.draw(effect3d, camera);

	// display what was drawn
	glfwSwapBuffers(window);
}

void listen()
{
	std::vector<Message> megaMessages = client.getRequests();
	for(Message& megaMessage : megaMessages)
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

void handleEvents(Message& events)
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
				Packet::Hitbox hb = event.readSimple<Packet::Hitbox>();
				std::string baseName = event.read();
				std::string topName = event.read();
				float mass = event.readSimple<float>();
				Packet::Team team = event.readSimple<Packet::Team>();
				int health = event.readSimple<int>();

				//create player
				Hitbox hitbox(hb.position, hb.width, hb.height, hb.depth, "Textures/blank.png");
				world.players.emplace_back(hitbox, world.getBase(baseName), world.getGun(topName), mass, playerId, false, team);
				world.players.back().health = health;
			}
			if (header == "setId")
			{
				world.player->id = playerId;
			}
			if (header == "disconnect")
			{
				for (int i = 0; i < world.players.size(); i++)
				{
					if (world.players[i].id == playerId)
					{
						world.players.erase(world.players.begin() + i);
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
				}
			}
			continue;
		}
	}
}
void handleUpdates(Message& updates)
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
				Packet::BodyState bodyState = update.readSimple<Packet::BodyState>();
				Quaternion topRotation = update.readSimple<Quaternion>();

				Tank& player = world.getPlayer(id);
				//check if it's main player
				if (player.id == 0)
					continue;
				player.tsPos = Interpolator(player.hitbox.center, bodyState.position);
				player.tsRot = Interpolator(player.hitbox.rotation, bodyState.rotation);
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
				if(player.health == player.base.maxHealth)
					player.deathAnimation.respawn();

			}
			continue;
		}
	}
}

