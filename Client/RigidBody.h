#pragma once
#include<glm/glm.hpp>
#include<memory>
#include"Mesh.h"
#include"Collider.h"


class RigidBody
{
public:
	//state
	glm::vec3 center;
	Quaternion rotation;

	//properties
	std::vector<Collider*> geometry;
	float inverseMass;
	glm::mat3 inersia;
	glm::mat3 inverseInersia;
	glm::mat3 worldInverseInersia;
	glm::mat3 worldInersia;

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
	RigidBody(glm::vec3 center, float mass, std::vector<Collider*> mesh, bool modifable);
	

	void integrate(float time);
	void addForce(glm::vec3 force);
	void addTorque(glm::vec3 torque);
	void addForce(glm::vec3 force, glm::vec3 point);
	glm::vec3 getVelocity(glm::vec3 pRel);
	void applyImpulse(glm::vec3 impulse, glm::vec3 point);
	glm::vec3 impulseImpact(glm::vec3 impulse, glm::vec3 pRel);
	glm::vec3 pushImpact(glm::vec3 push, glm::vec3 pRelOfPush, glm::vec3 pRel);
	void applyPush(glm::vec3 push, glm::vec3 point);
	void updateGeometry();
private:
	//extra
	bool modifable = false;
	void calculateInverseInersia();
	glm::mat3 getInverseInersia();
	glm::mat3 getInersia();

	//properties
	float maxPushAngle = 0.0f;
	float linearDamping = 0.9f;
	float angularDamping = 0.9f;
};