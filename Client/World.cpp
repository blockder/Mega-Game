#include "World.h"


World::World()
{
	hitboxMap.reserve(100);
}
void World::addCollisionMap(Mesh mesh)
{
	hitboxMap.push_back(mesh);
	collisionMap.push_back(RigidBody(0, &hitboxMap.back()));
}
