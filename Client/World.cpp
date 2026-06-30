#include "World.h"
#include"Hitbox.h"
#include"Model.h"
#include"RigidBody.h"
#include"Tank.h"


World::World(float chunkSize)
{
	collisionMap.reserve(100);
	chunks = Grid(chunkSize);
}
