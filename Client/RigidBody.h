#pragma once
#include<glm/glm.hpp>
#include<memory>
#include"Mesh.h"


class RigidBody
{
public:
	Mesh* geometry;
	float inverseMass;
	glm::mat3 inverseInersia;
	glm::mat3 worldInverseInersia;

	//speed
	glm::vec3 velocity;
	glm::vec3 angularVelocity;

	//acceleration
	glm::vec3 acceleration;
	glm::vec3 angularAcceleration;

	//force
	glm::vec3 netForce;
	glm::vec3 netTorque;

	RigidBody() = default;
	RigidBody(float mass, Mesh* mesh);
	

	void integrate(float time);
	void addForce(glm::vec3 force);
	void addForce(glm::vec3 force, glm::vec3 point);
	glm::vec3 getVelocity(glm::vec3 point);
	void applyImpulse(glm::vec3 impulse, glm::vec3 point);
	glm::vec3 impulseImpact(glm::vec3 impulse, glm::vec3 point);
	glm::vec3 pushImpact(glm::vec3 push, glm::vec3 pointOfPush, glm::vec3 Point);
	void applyPush(glm::vec3 push, glm::vec3 point);
private:
	void calculateInverseInersia();
	glm::mat3 getInverseInersia();
	float pushRotationResistace = 0.5f;
};