#pragma once
#include"Hitbox.h"
#include"RigidBody.h"
#include"Model.h"
#include"Packets.h"
#include"Interpolator.h"
#include"Bar.h"
#include"TankBase.h"
#include"Gun.h"
#include <memory>

namespace Network { class Client; }



class Tank
{
public:
	//movement
	Hitbox hitbox;
	RigidBody physics;

	//visual
	TankBase base;
	std::unique_ptr<Gun> gun;
	Bar hpBar;
	Bar ammoBar;
	

	//properties
	int id;
	Packet::Team team;
	float health;
	Interpolator tsPos;
	Interpolator tsRot;
	Interpolator tsTopRot;


	Tank() = default;
	Tank(Hitbox hitbox, TankBase base, std::unique_ptr<Gun> gun, float mass, int id, bool modifable, Packet::Team team);

	void movement(GLFWwindow* window, float time);
	void interpolate(float step);
	void sendTank(Network::Client& client);
	void sendMovement(Network::Client& client);
	void fire(Network::Client& client, GLFWwindow* window);
private:
	bool spacePress;

};