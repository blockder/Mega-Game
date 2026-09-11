#pragma once
#include"Model.h"
#include"Collider.h"
#include"Wheel.h"
#include"Collision.h"

class RigidBody;
class World;
class TankBase
{
public:
	Collider collider;
	Model model;
	int maxHealth;
	int bonusMaxHealth;
	float mass;
	bool onGround;
	bool locked;
	float speed;


	TankBase() = default;
	TankBase(Collider collider, Model baseModel, float mass, float speed, float turnAngle, int maxHealth, Spring spring);

	void initializeWheels();

	void movement(GLFWwindow* window, float time, RigidBody& physics, World& world);

private:
	//properties
	float turnAngle;


	//wheels
	std::vector<Wheel> wheels;
	void createWheels(Spring spring);

	
};