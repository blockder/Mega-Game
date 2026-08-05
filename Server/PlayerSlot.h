#pragma once
#include"Packets.h"
#include<string>

class PlayerSlot
{
public:
	int id;
	std::string name;
	bool ready;
	int client;

	PlayerSlot(int client, std::string name);
};