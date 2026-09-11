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
	onGround = false;
}

void Wheel::rayCast(World& world)
{
	//update p1
	spring.p1 = chassis->worldSpace(pRel);

	//update p2 actuall ray cast
	glm::vec3 localDown = chassis->rotation.rotate(glm::vec3(0, -1, 0));
	glm::vec3 hit;
	if (world.hitMap(spring.p1, localDown, hit))
	{
		spring.p2 = hit;

		spring.currentLength = glm::distance(spring.p1, spring.p2);

		//switch direction if p2 is above p1
		if (glm::dot(localDown, spring.p2 - spring.p1) < 0)
		{
			spring.p2 += 2.0f * (spring.p1 - spring.p2);
		}

		onGround = spring.currentLength < spring.restLength;
	}
	else
		onGround = false;
		
	
	
}


void Wheel::applyForce(RigidBody& physics, float time)
{
	//spring force
	spring.applyForce(&physics, nullptr);


	//spring damping force
	spring.applyDamping(&physics, nullptr, time);

	//directions
	glm::vec3 up = rotation.rotate(glm::vec3(0, 1, 0));
	glm::vec3 forward = rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 side = rotation.rotate(glm::vec3(1, 0, 0));

	//side force
	glm::vec3 pVelocity = physics.getVelocity(spring.p1 - physics.center);
	float lateralForce = -glm::dot(pVelocity, side) * sideFriction;
	physics.addForce(side * lateralForce, spring.p1);
	

	//forward force
	float longitudinalForce = -glm::dot(pVelocity, forward) * forwardFriction + power;
	physics.addForce(forward * longitudinalForce, spring.p1);


}