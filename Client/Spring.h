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
	RigidBody* r1;
	RigidBody* r2;
	float currentLength;

	Spring() = default;
	Spring(glm::vec3 p1, glm::vec3 p2, float k, float restLength, RigidBody* r1, RigidBody* r2);

	void applyForce();
	void applyDamping(float damping);
	void stickPoints(Mesh* m1, glm::vec3 p1, Mesh* m2, glm::vec3 p2);
	void setPoints();
	void setPoints(Mesh* m1, glm::vec3 p1, Mesh* m2, glm::vec3 p2);
private:
	glm::vec3 anchor1;
	glm::vec3 anchor2;
	Mesh* m1;
	Mesh* m2;
};