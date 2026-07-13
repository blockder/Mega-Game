#include "RigidBody.h"
#include "EngineMath.h"


RigidBody::RigidBody(float mass, Mesh* geom, bool modifable)
{
	this->modifable = modifable;
	this->geometry = geom;
	velocity = glm::vec3(0);
	angularVelocity = glm::vec3(0);
	angularAcceleration = glm::vec3(0);
	acceleration = glm::vec3(0);
	netForce = glm::vec3(0);
	netTorque = glm::vec3(0);

	inverseMass = 0;
	inverseInersia = glm::mat3(0);
	worldInverseInersia = glm::mat3(0);
	if (mass != 0)
	{
		inverseMass = 1 / mass;
		calculateInverseInersia();
		worldInverseInersia = getInverseInersia();
	}
}



void RigidBody::integrate(float time)
{
	//acceleration
	acceleration = netForce * inverseMass;
	angularAcceleration = worldInverseInersia * netTorque;

	//velocity
	velocity += acceleration * time;
	velocity *= glm::pow(linearDamping, time);
	angularVelocity += angularAcceleration * time;
	angularVelocity *= glm::pow(angularDamping, time);

	//position
	geometry->center += velocity * time;
	geometry->rotation = Quaternion(angularVelocity, glm::length(angularVelocity) * time) * geometry->rotation;
	geometry->rotation.normalize();
	worldInverseInersia = getInverseInersia();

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
	netForce += force;
	netTorque += glm::cross(force, geometry->center - point);
}
void RigidBody::addTorque(glm::vec3 torque)
{
	netTorque += torque;
}
void RigidBody::applyImpulse(glm::vec3 impulse, glm::vec3 pRel)
{
	this->velocity += inverseMass * impulse;
	this->angularVelocity += worldInverseInersia * glm::cross(impulse, -pRel);
}

glm::vec3 RigidBody::getVelocity(glm::vec3 pRel)
{
	//to get velocity you need -pRel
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

void RigidBody::applyPush(glm::vec3 push, glm::vec3 pRel)
{
	if (glm::length(push) == 0 || !modifable)
		return;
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
	
	geometry->center += linearChange;
	geometry->rotation = Quaternion(angularChange, glm::length(angularChange)) * geometry->rotation;
}

void RigidBody::calculateInverseInersia()
{
	std::vector<glm::vec3>& points = geometry->points;
	glm::mat3 inInersia;

	//calculate inersia in all 3 axis
	float Ix = 0, Iy = 0, Iz = 0, Ixy = 0, Ixz = 0, Iyz = 0;
	float m = 1 / inverseMass / points.size();
	for (glm::vec3 point : points)
	{
		point = point * geometry->scale;
		Ix += m * (point.y * point.y + point.z * point.z);
		Iy += m * (point.x * point.x + point.z * point.z);
		Iz += m * (point.y * point.y + point.x * point.x);

		Ixy += m * (point.x * point.y);
		Ixz += m * (point.x * point.z);
		Iyz += m * (point.y * point.z);
	}
	inInersia[0] = glm::vec3(Ix, -Ixy, -Ixz);
	inInersia[1] = glm::vec3(-Ixy, Iy, -Iyz);
	inInersia[2] = glm::vec3(-Ixz, -Iyz, Iz);

	inverseInersia = glm::inverse(inInersia);	
}
glm::mat3 RigidBody::getInverseInersia()
{
	glm::mat3 rot = glm::mat3(geometry->rotation.getMatrix());
	glm::mat3 Inrot = glm::inverse(rot);
	return rot * inverseInersia * Inrot;
	
}
