#pragma once
#include"Spring.h"
#include"RigidBody.h"
#include"Hitbox.h"

class World;

class Wheel
{
public:
	Quaternion rotation;
	Spring spring;
	Mesh* chassis;
	bool onGround;
	float forwardFriction;
	float sideFriction;
	float power;
	glm::vec3 suspensionDirection;

	Hitbox shit;

	Wheel() = default;
	Wheel(Mesh* chassis, glm::vec3 pRel, Spring spring, float forwardFriction, float sideFriction);
	void addSuspensionDirection(glm::vec3 direction);

	void rayCast(World& world);
	
	
	void applyForce(RigidBody& physics, float time);
private:
	glm::vec3 pRel;
	float us = 1.0;
	glm::vec3 floorNormal;
};