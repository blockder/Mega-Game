#include"TankBase.h"
#include"RigidBody.h"
#include"EngineMath.h"
#include"World.h"




TankBase::TankBase(Collider collider, Model baseModel, float mass, float speed, float turnAngle, int maxHealth, Spring spring)
{
	this->collider = collider;
	this->model = baseModel;
	this->mass = mass;
	this->speed = speed;
	this->turnAngle = turnAngle;
	this->maxHealth = maxHealth;
	bonusMaxHealth = 0;
	createWheels(spring);
	onGround = true;
	locked = false;

}

void TankBase::movement(GLFWwindow* window, float time, RigidBody& physics, World& world)
{
	
	//if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) return;
	if (onGround && !locked)
	{

		//forward and break
		int power = 0;
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
			power = speed;
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
			power = -speed;

		//turn left right
		int diffrential = 0;
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		{
			diffrential = turnAngle * 10;
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		{
			diffrential = -turnAngle * 10;
		}

		wheels[0].power = power + diffrential;
		wheels[1].power = power - diffrential;
		wheels[2].power = power - diffrential;
		wheels[3].power = power + diffrential;
	}
	

	//force generator
	for (Wheel& wheel : wheels)
	{
		wheel.rotation = physics.rotation;
		wheel.rayCast(world);
		if(wheel.onGround)
			wheel.applyForce(physics, time);

	}
	

}






void TankBase::createWheels(Spring spring)
{

	//create wheels
	Wheel fl(&collider.hitbox, collider.hitbox.points[0] + glm::vec3(0, 0, -0.1), spring, 10, 10);
	Wheel fr(&collider.hitbox, collider.hitbox.points[3] + glm::vec3(0, 0, -0.1), spring, 10, 20);
	Wheel br(&collider.hitbox, collider.hitbox.points[2] + glm::vec3(0, 0, 0.1), spring, 10, 20);
	Wheel bl(&collider.hitbox, collider.hitbox.points[1] + glm::vec3(0, 0, 0.1), spring, 10, 20);

	//push 
	wheels.push_back(fl);
	wheels.push_back(fr);
	wheels.push_back(br);
	wheels.push_back(bl);
}

void TankBase::initializeWheels()
{
	for (Wheel& wheel : wheels)
	{
		wheel.chassis = &collider.hitbox;
	}
}
