#include "RigidBody.h"
#include"Math.h"


RigidBody::RigidBody(float mass, Mesh* geom)
{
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
	angularVelocity += angularAcceleration * time;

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
void RigidBody::applyImpulse(glm::vec3 impulse, glm::vec3 point)
{
	this->velocity += inverseMass * impulse;
	this->angularVelocity += worldInverseInersia * glm::cross(impulse, geometry->center - point);
}

glm::vec3 RigidBody::getVelocity(glm::vec3 point)
{
	//to get velocity you need -pRel
	return glm::cross(angularVelocity, point - geometry->center) + velocity;
}

glm::vec3 RigidBody::impulseImpact(glm::vec3 impulse, glm::vec3 point)
{
	glm::vec3 pRel = geometry->center - point;
	glm::vec3 linearVelocityChange = impulse * inverseMass;
	glm::vec3 angularVelocityChange = glm::cross(worldInverseInersia * glm::cross(impulse, pRel), -pRel);
	return linearVelocityChange + angularVelocityChange;
}

glm::vec3 RigidBody::pushImpact(glm::vec3 push, glm::vec3 pointOfPush, glm::vec3 point)
{
	glm::vec3 linear = push * inverseMass;
	glm::vec3 angular = worldInverseInersia * glm::cross(push, geometry->center - pointOfPush);
	float angle = std::min(1.0f, glm::length(angular)* pushRotationResistace);
	Quaternion dr(angular, angle);
	glm::vec3 newPoint = dr.rotate(point - geometry->center) + geometry->center + linear;
	return newPoint - point;
}

void RigidBody::applyPush(glm::vec3 push, glm::vec3 point)
{
	glm::vec3 rot = worldInverseInersia * glm::cross(push, geometry->center - point);
	float angle = std::min(1.0f, glm::length(rot) * pushRotationResistace);
	Quaternion dr(rot, angle);
	geometry->center += push * inverseMass;
	geometry->rotation = dr * geometry->rotation;
}

void RigidBody::calculateInverseInersia()
{
	std::vector<glm::vec3>& points = geometry->points;
	glm::mat3 inInersia;

	//calculate inersia in all 3 axis
	float Ix = 0, Iy = 0, Iz = 0, Ixy = 0, Ixz = 0, Iyz = 0;
	float m = 1 / inverseMass / points.size();
	for (int i = 0; i < points.size(); i++)
	{
		Ix += m * (points[i].y * points[i].y + points[i].z * points[i].z);
		Iy += m * (points[i].x * points[i].x + points[i].z * points[i].z);
		Iz += m * (points[i].y * points[i].y + points[i].x * points[i].x);

		Ixy += m * (points[i].x * points[i].y);
		Ixz += m * (points[i].x * points[i].z);
		Iyz += m * (points[i].y * points[i].z);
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
