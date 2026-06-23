#pragma once
#include"Hitbox.h"
#include"RigidBody.h"

class World
{
public:
	std::vector<Mesh> map;
	std::vector<Mesh> hitboxMap;
	std::vector<RigidBody> collisionMap;
	std::vector<RigidBody> dynamicObjects;

	World();

	void addCollisionMap(Mesh mesh);

private:

};