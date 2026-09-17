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
class Flag;
class Game;
class Shop;

class Tank
{
	friend class DeathAnimation;
	
public:
	//movement
	RigidBody physics;

	//visual
	bool render;
	bool glow;
	DeathAnimation deathAnimation;
	Text nameTag;

	//properties
	int id;
	Packet::Team team;
	std::string name;
	float health;
	TankBase base;
	std::unique_ptr<Gun> gun;
	Hitbox damageHitbox;

	//lerp
	Interpolator tsPos;
	Interpolator tsRot;
	Interpolator tsGunRot;

	//game stats
	unsigned int killCount;
	unsigned int landmines;
	Timer landmineTimer;


	Tank() = default;
	Tank(std::string name, TankBase base, std::unique_ptr<Gun> gun, int id, bool modifable, Flag& flag, glm::vec3 tankColor);

	void setCenter(glm::vec3 center);
	void setRotation(Quaternion rotation);
	void draw(Shader& render3d, Camera& camera);
	void drawOutline(Shader& effect3d, Camera& camera, bool xray);
	void movement(GLFWwindow* window, float time, Camera& camera, World& world);
	void interpolate(float step);
	void sendTank(Network::Client& client);
	void sendMovement(Network::Client& client);
	void fire(Game& game);
	bool xrayMode();
	void poopLandmine(World& world, GLFWwindow* window, Network::Client& client, UI& menu);

private:
	float extraHeight = 1.0f;
	bool spacePress;



};