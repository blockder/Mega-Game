#pragma once
#include"Model.h"
#include"Collider.h"
#include"Timer.h"
#include"Message.h"
#include"Client.h"
#include"Packets.h"


class Tank;
class Bar;


enum class GunType
{
	pistol,
};
class Gun
{
public:
	Collider collider;
	Model model;
	Quaternion rotation;
	GunType type;
	

	Gun(Collider collider, Model gunModel, GunType type, float turnAngle);
	virtual std::unique_ptr<Gun> clone() = 0;

	virtual void draw(Shader& shaderProgram, Shader& effect, Camera& camera);
	virtual void startAnimation() = 0;
	virtual void reloadAnimation(Bar& ammoBar, float tickRatio) = 0;
	void movement(GLFWwindow* window, float time);
	virtual void fire(Tank& tank, Network::Client& client, GLFWwindow* window) = 0;
	
private:
	float turnAngle;

};