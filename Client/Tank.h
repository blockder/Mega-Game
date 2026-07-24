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
#include"DeathAnimation.h"

namespace Network { class Client; }



class Tank
{
	friend class DeathAnimation;
public:
	//movement
	Hitbox hitbox;
	RigidBody physics;

	//visual
	TankBase base;
	std::unique_ptr<Gun> gun;
	Bar hpBar;
	Bar ammoBar;
	DeathAnimation deathAnimation;
	

	//properties
	int id;
	Packet::Team team;
	float health;
	Interpolator tsPos;
	Interpolator tsRot;
	Interpolator tsTopRot;


	Tank() = default;
	Tank(Hitbox hitbox, TankBase base, std::unique_ptr<Gun> gun, float mass, int id, bool modifable, Packet::Team team);

	void draw(Shader& render3d, Shader& effect, Camera& camera); 
	void movement(GLFWwindow* window, float time);
	void interpolate(float step);
	void sendTank(Network::Client& client);
	void sendMovement(Network::Client& client);
	void fire(Network::Client& client, GLFWwindow* window);
private:
	bool spacePress;
	void setCenter(glm::vec3 center);
	void setRotation(Quaternion rotation);



};