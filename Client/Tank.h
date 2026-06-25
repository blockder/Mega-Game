#pragma once
#include"Hitbox.h"
#include"RigidBody.h"
#include"Model.h"

struct GLFWwindow;

class Tank
{
public:
	//movement
	Hitbox hitbox;
	RigidBody physics;

	//visual
	Model model;

	Tank(Hitbox hitbox, Model model, float mass);

	void movement(GLFWwindow* window, float time);
private:
	//movement
	float speed = 5.0f;
	float turnAngle = 2.0f;

};