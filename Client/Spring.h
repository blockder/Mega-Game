#pragma once
#include<glm/glm.hpp>

class RigidBody;
class Mesh;

class Spring
{
public:
	glm::vec3 p1;
	glm::vec3 p2;
	float k;
	float restLength;
	float currentLength;
	float damping;

	Spring() = default;
	Spring(float k, float restLength, float damping);

	float applyForce(RigidBody* r1, RigidBody* r2);
	float applyDamping(RigidBody* r1, RigidBody* r2, float time, glm::vec3 direction);

};