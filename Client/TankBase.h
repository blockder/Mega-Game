#pragma once
#include"Model.h"
#include"Collider.h"
#include"Spring.h"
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
	TankBase(Collider collider, Model baseModel, float mass, float speed, float turnAngle, int maxHealth, float wheelHeight);
	void createWheels(RigidBody& physics);

	void movement(GLFWwindow* window, float time, RigidBody& physics, World& world);

private:
	//properties
	float turnAngle;
	float wheelHeight;
	void friction(GLFWwindow* window, float time, RigidBody& physics);

	//wheels
	std::vector<Spring> wheels;
	std::vector<Contact> wheelContacts;
	float u;
	std::vector<int> allowedContact;
	void updateWheels(World& world);
};