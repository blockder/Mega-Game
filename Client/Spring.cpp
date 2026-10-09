#include"Spring.h"
#include"RigidBody.h"
#include"EngineMath.h"
#include"Collision.h"

Spring::Spring(float k, float restLength, float damping)
{
	p1 = glm::vec3(0);
	p2 = glm::vec3(0);
	this->k = k;
	this->restLength = restLength;
	this->damping = damping;
}

float Spring::applyForce(RigidBody* r1, RigidBody* r2)
{
	currentLength = glm::distance(p1, p2);
	if (currentLength >= restLength || currentLength == 0)
		return 0;
	
	

	float force = (restLength - currentLength) * k;

	if(r1 != nullptr)
		r1->addForce((p1 - p2) / currentLength * force, p1);
	if (r2 != nullptr)
		r2->addForce((p2 - p1) / currentLength * force, p2);

	return force;
}

float Spring::applyDamping(RigidBody* r1, RigidBody* r2, float time, glm::vec3 direction)
{
	currentLength = glm::distance(p1, p2);
	if (currentLength >= restLength || currentLength < 0.1 )
		return 0;
	
	

	//calculate damping force
	glm::vec3 relVelocity = glm::vec3(0);
	if (r1 != nullptr)
		relVelocity += r1->getVelocity(p1);
	if (r2 != nullptr)
		relVelocity -= r2->getVelocity(p2);

	float currentSpeed = glm::dot(direction, relVelocity);
	float dampingForce = -currentSpeed * damping;
	float speedDirection = 0;
	if (std::abs(currentSpeed) > 0)
		speedDirection = currentSpeed / std::abs(currentSpeed);

	//collision dampign
	float c = -0.5;
	//if (currentLength < restLength / 2.0 && speedDirection == 1)
		//c = 0.0;
	
	//apply force
	if (r1 != nullptr)
	{
		Contact contact(r1, nullptr, direction * speedDirection , 0, p1, 0, c);
		//Collision::globalContacts.push_back(contact);
		r1->addForce(direction * dampingForce, p1);
	}
	if (r2 != nullptr)
	{
		Contact contact(r2, nullptr, direction * -speedDirection , 0, p2, 0, c);
		//Collision::globalContacts.push_back(contact);
		r2->addForce(-direction * dampingForce, p2);
	}

	return dampingForce;
}


