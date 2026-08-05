#include"PlayerSlot.h"

static int nextId = 0;

PlayerSlot::PlayerSlot(int client, std::string name)
{
	id = nextId;
	nextId++;
	ready = false;
	this->name = name;
	this->client = client;
}