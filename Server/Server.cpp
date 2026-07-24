#include"Server.h"
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include <iostream>
#include<vector>
#include"World.h"
#include"Player.h"
#include"Packets.h"


//network settings
Network::Server server;

//game settings
int TPS = 20;
World world;

void gameTick();
void listen();
void handleEvents(Message& events, int client);
void handleUpdates(Message& updates, int client);

int main()
{
	//initialize glfw
	glfwInit();
   //initialize winsock
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	//create server
	server = Network::Server("127.0.0.1", 5555, 1);

	//create world
	world = World(10);
	world.loadMap("Models/testerMap.obj", "Models/mapTransform.json");
	std::cout << "loaded map" << std::endl;

	

	//game loop
	double currentTime = 0, prevTick = 0;
	while (true)
	{
		currentTime = glfwGetTime();
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick();
		}
	}
}

void gameTick()
{
	listen();

	world.sendPlayerMovement(server);
	world.sendFlags(server);

	

	server.sendEvents(false);
	server.sendUpdates();
}

void listen()
{
	Message megaMessage;
	int client;
	while (server.getRequest(megaMessage, client))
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

void handleEvents(Message& events, int client)
{
	while (events.length > 0)
	{
		Message event = events.readMessage();
		int messageId = event.readSimple<int>();

		std::string header = event.read();
		if (header == "player")
		{
			header = event.read();
			if (header == "new player")
			{
				//read message
				Packet::Hitbox hitboxP = event.readSimple<Packet::Hitbox>();
				std::string baseName = event.read();
				std::string topName = event.read();
				float mass = event.readSimple<float>();
				Packet::Team team = event.readSimple<Packet::Team>();
				float health = event.readSimple<float>();

				//create new player
				Mesh playerHitbox = Mesh(hitboxP.position, hitboxP.width, hitboxP.height, hitboxP.depth);
				world.playerlist.push_back(Player (client, playerHitbox, baseName, topName, mass, team, health));
				int newPlayerId = world.playerlist.back().id;


				std::cout << topName << " " << newPlayerId << " logged in" << std::endl;

				//send new player to all clients
				Message output("player");
				output.addSimple(newPlayerId);
				output.add("new player");
				output.addSimple(hitboxP);
				output.add(baseName);
				output.add(topName);
				output.addSimple(mass);
				output.addSimple(team);
				output.addSimple(health);
				server.addEvent(output, client, Network::ALL, false);

				//send all online players to new player
				for (int i = 0; i < world.playerlist.size() - 1; i++)
				{
					Player& player = world.playerlist[i];
					Packet::Hitbox pHitbox(player.hitbox.center, player.hitbox.rotation, player.hitbox.scale.x, player.hitbox.scale.y, player.hitbox.scale.z);
					Message output2("player");
					output2.addSimple(player.id);
					output2.add("new player");
					output2.addSimple(pHitbox);
					output2.add(player.baseName);
					output2.add(player.topName);
					output2.addSimple(mass);
					output2.addSimple(player.team);
					output2.addSimple(player.health);
					server.addEvent(output2, client, Network::ONE, false);
				}

				//send id to new player
				Message output3("player");
				output3.addSimple(newPlayerId);
				output3.add("setId");
				server.addEvent(output3, client, Network::ONE, false);

				//send flags to new player
				world.red.sendFlag(server);
				world.blue.sendFlag(server);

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
				server.DisconnectClient(client);

				//send all players to delete player
				Message output("player");
				output.addSimple(id);
				output.add("disconnect");
				server.addEvent(output, client, Network::ALL, false);
			}
			continue;
		}
		if (header == "bullet")
		{
			//read message
			Packet::Bullet bullet = event.readSimple<Packet::Bullet>();
			
			//tell everyone player shot
			Message playerShot("player");
			playerShot.addSimple(bullet.playerId);
			playerShot.add("fire");
			server.addEvent(playerShot, world.getPlayer(bullet.playerId).client, Network::ALL, false);
			
			//check if hit player
			int playerId;
			float playerDis;
			if (world.hitPlayer(bullet.playerId, bullet.loc, bullet.direction, playerId, playerDis))
			{
				//check if hit a block
				float blockDis;
				if (world.hitMap(bullet.loc, bullet.direction, blockDis, 10) && blockDis < playerDis)
					continue;
				
				//update health
				Player& player = world.getPlayer(playerId);
				player.health -= glm::min(player.health, bullet.damage);
			

				//send hit message
				Message output("player");
				output.addSimple(playerId);
				output.add("health");
				output.addSimple(player.health);
				server.addUpdate(output, -1, Network::ALL);
			}
			continue;
		}
	}
}
void handleUpdates(Message& updates, int client)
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

				//update player
				player.hitbox.center = bodyState.position;
				player.hitbox.rotation = bodyState.rotation;
				player.gunRotation = topRotation;
				player.velocity = bodyState.velocity;
				player.angularVelocity = bodyState.angularVelocity;

			}
			if (header == "health")
			{
				float health = update.readSimple<float>();
				Player& player = world.getPlayer(id);

				//update player health
				player.health = health;

				//send update to everyone
				Message output("player");
				output.addSimple(id);
				output.add("health");
				output.addSimple(health);
				server.addUpdate(output, player.client, Network::ALL);
			}
		}
	}
}