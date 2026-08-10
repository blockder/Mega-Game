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
#include"Text.h"


namespace Network { class Client; }
class World;


class Tank
{
	friend class DeathAnimation;
	
public:
	//movement
	RigidBody physics;

	//visual
	bool render;
	TankBase base;
	std::unique_ptr<Gun> gun;
	Bar hpBar;
	Bar ammoBar;
	DeathAnimation deathAnimation;
	Text nameTag;

	//properties
	int id;
	Packet::Team team;
	std::string name;
	float health;

	//lerp
	Interpolator tsPos;
	Interpolator tsRot;
	Interpolator tsTopRot;


	Tank() = default;
	Tank(std::string name, glm::vec3 center, TankBase base, std::unique_ptr<Gun> gun, int id, bool modifable, Packet::Team team);

	void draw(Shader& render3d, Shader& effect, Shader& render2d, Camera& camera);
	void movement(GLFWwindow* window, float time, Camera& camera);
	void interpolate(float step);
	void sendTank(Network::Client& client);
	void sendMovement(Network::Client& client);
	void fire(Network::Client& client, GLFWwindow* window, World& world);
private:

	bool spacePress;
	void setCenter(glm::vec3 center);
	void setRotation(Quaternion rotation);



};