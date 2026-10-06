#pragma once
#include<string>
#include"Packets.h"
#include"Profile.h"

class Session
{
public:
	int mode;
	Profile user;
	unsigned int mapId;
	Packet::Team team;
	

};