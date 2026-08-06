#pragma once
#include"Model.h"
#include"Collider.h"

class RigidBody;
class TankBase
{
public:
	Collider collider;
	Model model;
	int maxHealth;
	float mass;
	glm::vec3 size;
	bool onGround;
	bool locked;


	TankBase() = default;
	TankBase(Collider collider, Model baseModel, glm::vec3 size, float mass, float speed, float turnAngle, int maxHealth);

	void movement(GLFWwindow* window, float time, RigidBody& physics);

private:

	float speed;
	float turnAngle;
	void friction(GLFWwindow* window, float time, RigidBody& physics);
};