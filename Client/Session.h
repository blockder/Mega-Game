#pragma once
#include<string>
#include"Packets.h"
#include"Profile.h"

class Session
{
public:
	int mode;
	Profile user;
	std::string mapName;
	Packet::Team team;


};