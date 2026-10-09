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
	locked = false;

}

void TankBase::movement(GLFWwindow* window, float time, RigidBody& physics, World& world)
{
	
	//if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) return;
	int power = 0;
	int diffrential = 0;
	if (!locked)
	{
		//turn left right
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		{
			diffrential = turnAngle * 5;
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		{
			diffrential = -turnAngle * 5;
		}

		//forward and break
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
			power = speed;
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		{
			power = -speed;
			diffrential *= -1;
		}

	}
	//big wheels
	wheels[0].power = power + diffrential;
	wheels[1].power = power - diffrential;
	wheels[2].power = power - diffrential;
	wheels[3].power = power + diffrential;

	//small wheels
	wheels[4].power = power + diffrential;
	wheels[5].power = power - diffrential;
	wheels[6].power = power - diffrential;
	wheels[7].power = power + diffrential;

	
	

	//force generator
	for (Wheel& wheel : wheels)
	{
		wheel.rotation = physics.rotation;
		wheel.rayCast(world);
		if (wheel.onGround)
		{
			wheel.applyForce(physics, time);
		}
	}



	
	

}






void TankBase::createWheels(Spring spring)
{
	//big wheels
	{
		//create wheels
		Wheel fl(&collider.hitbox, collider.hitbox.points[0] + glm::vec3(0, 0, 0.5), spring, 10, 30);
		Wheel fr(&collider.hitbox, collider.hitbox.points[3] + glm::vec3(0, 0, 0.5), spring, 10, 30);
		Wheel br(&collider.hitbox, collider.hitbox.points[2] + glm::vec3(0, 0, -0.5), spring, 10, 30);
		Wheel bl(&collider.hitbox, collider.hitbox.points[1] + glm::vec3(0, 0, -0.5), spring, 10, 30);

		//push 
		wheels.push_back(fl);
		wheels.push_back(fr);
		wheels.push_back(br);
		wheels.push_back(bl);
	}
	//small wheels
	{
		Spring smallSpring = spring;
		smallSpring.restLength -= 0.0f;

		//create wheels
		Wheel fl(&collider.hitbox, collider.hitbox.points[0] + glm::vec3(-0.2, 0, -0.1), smallSpring, 10, 10);
		Wheel fr(&collider.hitbox, collider.hitbox.points[3] + glm::vec3(0.2, 0, -0.1), smallSpring, 10, 10);
		Wheel br(&collider.hitbox, collider.hitbox.points[2] + glm::vec3(0.2, 0, 0.1), smallSpring, 10, 10);
		Wheel bl(&collider.hitbox, collider.hitbox.points[1] + glm::vec3(-0.2, 0, 0.1), smallSpring, 10, 10);


		//push 
		wheels.push_back(fl);
		wheels.push_back(fr);
		wheels.push_back(br);
		wheels.push_back(bl);
	}
}

void TankBase::initializeWheels()
{
	for (Wheel& wheel : wheels)
	{
		wheel.chassis = &collider.hitbox;
	}
}
