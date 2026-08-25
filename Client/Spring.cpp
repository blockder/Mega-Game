#include"Spring.h"
#include"RigidBody.h"
#include"EngineMath.h"

Spring::Spring(glm::vec3 p1, glm::vec3 p2, float k, float restLength, RigidBody* r1, RigidBody* r2)
{
	this->p1 = p1;
	this->p2 = p2;
	this->k = k;
	this->restLength = restLength;
	this->r1 = r1;
	this->r2 = r2;
}

void Spring::applyForce()
{
	currentLength = glm::distance(p1, p2);
	if (currentLength >= restLength)
		return;

	float force = (restLength - currentLength) * k / currentLength;

	if(r1 != nullptr)
		r1->addForce((p1 - p2) * force, p1);
	if (r2 != nullptr)
		r2->addForce((p2 - p1) * force, p2);
}

void Spring::applyDamping(float damping)
{
	if (currentLength >= restLength || currentLength < 0.1)
		return;

	//calculate damping
	glm::vec3 relVelocity = glm::vec3(0);
	if (r1 != nullptr)
		relVelocity += r1->getVelocity(p1 - r1->center);
	if (r2 != nullptr)
		relVelocity -= r2->getVelocity(p2 - r2->center);
	float dampingForce = -glm::dot(p1 - p2, relVelocity) / currentLength * damping;

	//aplly force
	if (r1 != nullptr)
		r1->addForce((p1 - p2) * dampingForce / r1->inverseMass, p1);
	if (r2 != nullptr)
		r2->addForce((p2 - p1) * dampingForce / r2->inverseMass, p2);
}

void Spring::stickPoints(Mesh* m1, glm::vec3 p1, Mesh* m2, glm::vec3 p2)
{
	this->m1 = m1;
	this->m2 = m2;
	this->anchor1 = p1;
	this->anchor2 = p2;
}

void Spring::setPoints()
{
	setPoints(m1, anchor1, m2, anchor2);
}

void Spring::setPoints(Mesh* m1, glm::vec3 p1, Mesh* m2, glm::vec3 p2)
{
	if (m1 != nullptr)
	{
		this->p1 = m1->worldSpace(p1);
	}
	if (m2 != nullptr)
	{
		this->p2 = m2->worldSpace(p2);
	}
}
