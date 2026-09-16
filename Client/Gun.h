#pragma once
#include"Model.h"
#include"Collider.h"
#include"Timer.h"
#include"Message.h"
#include"Client.h"
#include"Packets.h"
#include"Interpolator.h"
#include<functional>
#include"Sound.h"


class Tank;
class Bar;
class Camera;
class World;
class Game;
class Button;
class Item;
class UI;


enum class GunType
{
	pistol,
	lazer,
	sniper,
	Minigun,
	flame,

};
class Gun
{
public:
	Collider collider;
	Model model;
	Quaternion rotation;
	GunType type;
	
	Gun(Collider colldier, Model gunModel, GunType type, float turnAngle);

	//virtual functions
	virtual std::unique_ptr<Gun> clone() = 0;
	void draw(Shader& render3d, Camera& camera);
	virtual void drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera) = 0;
	virtual void startAnimation() = 0;
	virtual void Animation(Bar& ammoBar, float tickRatio) = 0;
	virtual void movement(Tank& tank, GLFWwindow* window, float time, Camera& camera);
	virtual void updateCenter(Tank& tank);
	virtual void updateRotation(Tank& tank);
	virtual void fire(Game& game) = 0;
	virtual void reset(Bar& ammoBar) = 0;
	virtual Item getUpgradeItem() = 0;
	virtual Button getUpgradeButton(Item* item) = 0;
	
protected:
	float turnAngle;
	void sendBullet(Network::Client& client, int id, glm::vec3 loc, glm::vec3 ray, float damage);
	virtual void markPlayers(World& world, bool readyToFire);
	
	
};