#include"TankBase.h"
#include"RigidBody.h"
#include"EngineMath.h"
#include"World.h"




TankBase::TankBase(Collider collider, Model baseModel, float mass, float speed, float turnAngle, int maxHealth, float wheelHeight)
{
	this->collider = collider;
	this->model = baseModel;
	this->mass = mass;
	this->speed = speed;
	this->turnAngle = turnAngle;
	this->maxHealth = maxHealth;
	bonusMaxHealth = 0;
	this->wheelHeight = wheelHeight;
	onGround = true;
	locked = false;
	u = 0.5;
}

void TankBase::movement(GLFWwindow* window, float time, RigidBody& physics, World& world)
{
	updateWheels(world);

	if (!onGround || locked) return;
	onGround = false;

	friction(window, time, physics);
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) return;
	

	glm::vec3 front = physics.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = physics.rotation.rotate(glm::vec3(0, 1, 0));

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		physics.addForce(front * speed, physics.center -up * 0.5f - front * 0.8f);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		physics.addForce(front * -speed, physics.center -up * 0.5f + front * 0.8f);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		physics.rotation = Quaternion(up, turnAngle * time) * physics.rotation;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		physics.rotation = Quaternion(up, -turnAngle * time) * physics.rotation;
	}
	allowedContact.clear();
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_RELEASE)
	{
		//wheels[0].r1->applyImpulse(front * -1.0f, wheels[0].p1 - wheels[0].r1->center);
		//wheels[1].r1->applyImpulse(front * -1.0f, wheels[1].p1 - wheels[1].r1->center);
		allowedContact = { 0, 1 };
	
	}
	if(glfwGetKey(window, GLFW_KEY_S) == GLFW_RELEASE)
	{
		//wheels[2].r1->applyImpulse(front * 1.0f, wheels[2].p1 - wheels[2].r1->center);
		//wheels[3].r1->applyImpulse(front * 1.0f, wheels[3].p1 - wheels[3].r1->center);
		allowedContact = { 2, 3 };

	}


}

void TankBase::updateWheels(World& world)
{
	glm::vec3 down = collider.hitbox.rotation.rotate(glm::vec3(0, -1, 0));
	for (Spring& spring : wheels)
	{
		spring.setPoints();

		//ray cast
		glm::vec3 hit;
		if (world.hitMap(spring.p1, down, hit))
		{
			spring.p2 = hit;
			spring.applyForce();
			spring.applyDamping(10);

			//generate contact
			
			if (spring.currentLength < spring.restLength )
			{	
				onGround = true;
				Contact contact(spring.r1, spring.r2, down, 0, spring.p1, u);
				Collision::globalContacts.push_back(contact);
				
			}
		
		}
	}


}



void TankBase::friction(GLFWwindow* window, float time, RigidBody& physics)
{

	glm::vec3 front = physics.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 side = physics.rotation.rotate(glm::vec3(1, 0, 0));
	glm::vec3 up = physics.rotation.rotate(glm::vec3(0, 1, 0));

	//side friction
	float sideFriction = -glm::dot(side, physics.velocity) * 25.0f;
	if (std::abs(sideFriction) > 1.0f)
		physics.addForce(side * sideFriction);

	//front friction
	float frontFriction = -glm::dot(front, physics.velocity) * 35.0f;
	if (std::abs(frontFriction) > 1.0f)
		physics.addForce(front * frontFriction);

	//anti pitch
	float pitch = -glm::dot(up, physics.angularVelocity) * 17.0f;
	if (std::abs(pitch) > 0.1f)
		physics.addTorque(up * pitch * 20.0f);
}

void TankBase::createWheels(RigidBody& physics)
{
	//create springs
	Spring fl(glm::vec3(0), glm::vec3(0), 200, wheelHeight, &physics, nullptr);
	Spring fr(glm::vec3(0), glm::vec3(0), 200, wheelHeight, &physics, nullptr);
	Spring br(glm::vec3(0), glm::vec3(0), 200, wheelHeight, &physics, nullptr);
	Spring bl(glm::vec3(0), glm::vec3(0), 200, wheelHeight, &physics, nullptr);

	//set points
	fl.stickPoints(&collider.hitbox, collider.hitbox.points[0] , nullptr, glm::vec3(0));
	fr.stickPoints(&collider.hitbox, collider.hitbox.points[3] , nullptr, glm::vec3(0));
	br.stickPoints(&collider.hitbox, collider.hitbox.points[2] , nullptr, glm::vec3(0));
	bl.stickPoints(&collider.hitbox, collider.hitbox.points[1] , nullptr, glm::vec3(0));

	//push 
	wheels.push_back(fl);
	wheels.push_back(fr);
	wheels.push_back(br);
	wheels.push_back(bl);
}
