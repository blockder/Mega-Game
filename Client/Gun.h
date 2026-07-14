#pragma once
#include"Model.h"
#include"Timer.h"
#include"Message.h"
#include"Client.h"
#include"Packets.h"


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

	virtual void draw(Shader& shaderProgram, Camera& camera);
	void movement(GLFWwindow* window, float time);
	Quaternion getRotation();
private:
	Quaternion rotation;
	float turnAngle;

};