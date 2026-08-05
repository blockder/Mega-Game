#pragma once
#include<string>
#include"Packets.h"

class Session
{
public:
	int mode;
	std::string username;
	std::string baseName;
	std::string gunName;
	std::string mapName;
	Packet::Team team;


};