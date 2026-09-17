#include "RigidBody.h"
#include "EngineMath.h"
#include <cmath>


RigidBody::RigidBody(glm::vec3 center, float mass, std::vector<Collider*> geom, bool modifable)
{
	this->center = center;
	this->modifable = modifable;
	this->geometry = geom;
	velocity = glm::vec3(0);
	angularVelocity = glm::vec3(0);
	angularAcceleration = glm::vec3(0);
	acceleration = glm::vec3(0);
	netForce = glm::vec3(0);
	netTorque = glm::vec3(0);
	updateGeometry();

	inverseMass = 0;
	inverseInersia = glm::mat3(0);
	inersia = glm::mat3(0);
	worldInverseInersia = glm::mat3(0);
	worldInersia = glm::mat3(0);
	if (mass != 0)
	{
		inverseMass = 1 / mass;
		calculateInverseInersia();
		worldInverseInersia = getInverseInersia();
		worldInersia = getInersia();
	}
	
}



void RigidBody::integrate(float time)
{
	//acceleration
	acceleration = netForce * inverseMass;
	angularAcceleration = worldInverseInersia * (netTorque); //- (glm::cross(angularVelocity, worldInersia * angularVelocity)));

	//velocity
	velocity += acceleration * time;
	velocity *= glm::pow(linearDamping, time);
	angularVelocity += angularAcceleration * time;
	angularVelocity *= glm::pow(angularDamping, time);

	//position
	center += velocity * time;
	rotation = Quaternion(angularVelocity, glm::length(angularVelocity) * time) * rotation;
	rotation.normalize();
	updateGeometry();
	worldInverseInersia = getInverseInersia();
	worldInersia = getInersia();

	//reset forces
	netForce = glm::vec3(0);
	netTorque = glm::vec3(0);
}

void RigidBody::addForce(glm::vec3 force)
{
	netForce += force;
}
void RigidBody::addForce(glm::vec3 force, glm::vec3 point)
{
	glm::vec3 pRel = point - center;
	netForce += force;
	netTorque += glm::cross(force, -pRel);
}
void RigidBody::addTorque(glm::vec3 torque)
{
	netTorque += torque;
}
void RigidBody::applyImpulse(glm::vec3 impulse, glm::vec3 point)
{
	glm::vec3 pRel = point - center;
	this->velocity += inverseMass * impulse;
	this->angularVelocity += worldInverseInersia * glm::cross(impulse, -pRel);
}

glm::vec3 RigidBody::getVelocity(glm::vec3 point)
{
	//to get velocity you need -pRel
	glm::vec3 pRel = point - center;
	return glm::cross(angularVelocity, pRel) + velocity;
}

glm::vec3 RigidBody::impulseImpact(glm::vec3 impulse, glm::vec3 pRel)
{
	glm::vec3 linearVelocityChange = impulse * inverseMass;
	glm::vec3 angularVelocityChange = glm::cross(worldInverseInersia * glm::cross(impulse, -pRel), pRel);
	return linearVelocityChange + angularVelocityChange;
}

glm::vec3 RigidBody::pushImpact(glm::vec3 push, glm::vec3 pRelOfPush, glm::vec3 pRel)
{
	glm::vec3 linearChange = push * inverseMass;
	glm::vec3 angularChange = worldInverseInersia * glm::cross(push, -pRelOfPush);
	float angle = glm::length(angularChange);
	if (angle > maxPushAngle)
	{
		glm::vec3 rotDirection = glm::normalize(angularChange);
		angularChange = rotDirection * maxPushAngle;

		//transfter to linear what got removed
		glm::vec3 unitPush = glm::normalize(push);
		linearChange += (angle - maxPushAngle) * glm::dot(glm::cross(rotDirection, pRelOfPush), unitPush) * unitPush;
	}
	
	return glm::cross(angularChange, pRel) + linearChange;
}

void RigidBody::applyPush(glm::vec3 push, glm::vec3 point)
{
	if (glm::length(push) == 0 || !modifable)
		return;
	glm::vec3 pRel = point - center;
	glm::vec3 linearChange = push * inverseMass;
	glm::vec3 angularChange = worldInverseInersia * glm::cross(push, -pRel);
	float angle = glm::length(angularChange);
	if (angle > maxPushAngle)
	{
		glm::vec3 rotDirection = glm::normalize(angularChange);
		angularChange = rotDirection * maxPushAngle;

		//transfter to linear what got removed
		glm::vec3 unitPush = glm::normalize(push);
		linearChange += (angle - maxPushAngle) * glm::dot(glm::cross(rotDirection, pRel), unitPush) * unitPush;
	}
	
	center += linearChange;
	rotation = Quaternion(angularChange, glm::length(angularChange)) * rotation;
}

void RigidBody::calculateInverseInersia()
{
	//get points
	std::vector<glm::vec3> points;
	Quaternion inverseRotation = rotation.inverse();
	for (Collider*& collider : geometry)
	{
		for (glm::vec3& point : collider->hitbox.points)
		{
			points.push_back(inverseRotation.rotate(collider->hitbox.worldSpace(point) - center));
		}
	}
	glm::mat3 Inersia;

	//calculate inersia in all 3 axis
	float Ix = 0, Iy = 0, Iz = 0, Ixy = 0, Ixz = 0, Iyz = 0;
	float m = 1.0 / inverseMass / (int)points.size();
	for (glm::vec3 point : points)
	{
		Ix += m * (point.y * point.y + point.z * point.z);
		Iy += m * (point.x * point.x + point.z * point.z);
		Iz += m * (point.y * point.y + point.x * point.x);

		Ixy += m * (point.x * point.y);
		Ixz += m * (point.x * point.z);
		Iyz += m * (point.y * point.z);
	}
	Inersia[0] = glm::vec3(Ix, -Ixy, -Ixz);
	Inersia[1] = glm::vec3(-Ixy, Iy, -Iyz);
	Inersia[2] = glm::vec3(-Ixz, -Iyz, Iz);

	inersia = Inersia;
	inverseInersia = glm::inverse(Inersia);
}
glm::mat3 RigidBody::getInverseInersia()
{
	glm::mat3 rot = glm::mat3(rotation.getMatrix());
	glm::mat3 Inrot = glm::inverse(rot);
	return rot * inverseInersia * Inrot;
	
}
glm::mat3 RigidBody::getInersia()
{
	glm::mat3 rot = glm::mat3(rotation.getMatrix());
	glm::mat3 Inrot = glm::inverse(rot);
	return rot * inersia * Inrot;
}
void RigidBody::updateGeometry()
{
	for (Collider*& collider : geometry)
	{
		collider->hitbox.rotation = rotation * collider->transform.rotation;
		collider->hitbox.center = center + rotation.rotate(collider->transform.position);
	}
}
