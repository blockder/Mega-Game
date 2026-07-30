#include"PlayerSlot.h"

static int nextId = 0;

PlayerSlot::PlayerSlot()
{
	id = nextId;
	nextId++;
	ready = false;
}