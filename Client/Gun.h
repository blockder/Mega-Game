#pragma once
#include"Model.h"
#include"Timer.h"
#include"Message.h"
#include"Client.h"
#include"Packets.h"

class Tank;


enum class GunType
{
	pistol,
};
class Gun
{
public:
	Model model;
	GunType type;
	

	Gun(Model gunModel, GunType type, float turnAngle);
	virtual std::unique_ptr<Gun> clone() = 0;

	virtual void draw(Shader& shaderProgram, Shader& effect, Camera& camera);
	virtual void startAnimation() = 0;
	void movement(GLFWwindow* window, float time);
	virtual void fire(Tank& tank, Network::Client& client, GLFWwindow* window) = 0;
	Quaternion getRotation();
private:
	Quaternion rotation;
	float turnAngle;

};