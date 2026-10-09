#include"Wheel.h"
#include"World.h"
#include"EngineMath.h"

Wheel::Wheel(Mesh* chassis, glm::vec3 pRel, Spring spring, float forwardFriction, float sideFriction)
{
	this->chassis = chassis;
	this->pRel = pRel;
	this->spring = spring;
	this->forwardFriction = forwardFriction;
	this->sideFriction = sideFriction;
	this->suspensionDirection = glm::vec3(0);
	onGround = false;
	power = 0;
	floorNormal = glm::vec3(0, 1, 0);

	shit = Hitbox(glm::vec3(0), 0.1, 0.1, 0.1, "Textures/blank.png");
}

void Wheel::addSuspensionDirection(glm::vec3 direction)
{
	this->suspensionDirection = glm::normalize(direction);
}

void Wheel::rayCast(World& world)
{
	//update p1
	spring.p1 = chassis->worldSpace(pRel);

	//update p2 actuall ray cast
	bool foundGround = false;
	glm::vec3 hit;

	//specific direction to cast ray
	if (glm::length(suspensionDirection) > 0)
		foundGround = world.hitMap(spring.p1, rotation.rotate(suspensionDirection), 10, hit);

	//sphere cast
	else
		foundGround = world.scanMap(spring.p1, spring.restLength, hit, floorNormal);
	
	if (!foundGround)
	{
		onGround = false;
		return;
	}

	//found ground
	spring.p2 = hit;
	shit.center = spring.p2;
	spring.currentLength = glm::distance(spring.p1, spring.p2);
	onGround = spring.currentLength < spring.restLength;

	//switch if p2 is above p1
	if (glm::dot(floorNormal, spring.p1 - spring.p2) < 0)
	{
		spring.p2 += 2.0f * (spring.p1 - spring.p2);
	}
	
}


void Wheel::applyForce(RigidBody& physics, float time)
{
	//spring force
	spring.applyForce(&physics, nullptr);

	
	//spring damping force
	spring.applyDamping(&physics, nullptr, time, rotation.rotate(glm::vec3(0, 1,0)));

	//directions
	glm::vec3 up = floorNormal;
	glm::vec3 forward = rotation.rotate(glm::vec3(0, 0, -1));
	forward = glm::normalize(forward - up * glm::dot(up, forward));
	glm::vec3 side = rotation.rotate(glm::vec3(1, 0, 0));
	side = glm::normalize(side - up * glm::dot(side, up));
	glm::vec3 pof = spring.p1;

	//side force
	glm::vec3 pVelocity = physics.getVelocity(pof);
	float lateralForce = -glm::dot(pVelocity, side) * sideFriction;
	physics.addForce(side * lateralForce, pof);
	

	//forward force
	float longitudinalForce = -glm::dot(pVelocity, forward) * forwardFriction + power;
	physics.addForce(forward * longitudinalForce, pof);
	
	

}