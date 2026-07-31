#pragma once
#include"Packets.h"

class PlayerSlot
{
public:
	int id;
	bool ready;
	int client;

	PlayerSlot(int client);
};