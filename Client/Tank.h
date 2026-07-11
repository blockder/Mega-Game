#pragma once
#include"Hitbox.h"
#include"RigidBody.h"
#include"Model.h"
#include"Packets.h"
#include"TargetState.h"
#include"Bar.h"
namespace Network { class Client; }



class Tank
{
public:
	//movement
	Hitbox hitbox;
	RigidBody physics;

	//visual
	Model model;
	Bar hpBar;
	Bar ammoBar;

	//properties
	int id;
	TargetState ts;
	int health;

	Tank() = default;
	Tank(Hitbox hitbox, Model model, float mass, int id, bool modifable);

	void movement(GLFWwindow* window, float time);
	void interpolate(float jump);
	void sendTank(Network::Client& client);
	void sendMovement(Network::Client& client);
private:
	//movement
	float speed = 250.0f;
	float turnAngle = 2.0f;
	void friction(GLFWwindow* window, float time);

};