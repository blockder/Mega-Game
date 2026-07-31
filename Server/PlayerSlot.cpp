#include"PlayerSlot.h"

static int nextId = 0;

PlayerSlot::PlayerSlot(int client)
{
	id = nextId;
	nextId++;
	ready = false;
	this->client = client;
}