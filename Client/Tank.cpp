#include"Tank.h"

Tank::Tank(Hitbox hitbox, Model model, float mass)
{
	//movement
	this->hitbox = hitbox;
	physics = RigidBody(mass, &this->hitbox);

	//visual
	this->model = model;
}

void Tank::movement(GLFWwindow* window, float time)
{
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		return;
	glm::vec3 front = hitbox.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = hitbox.rotation.rotate(glm::vec3(0, 1, 0));

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		if(glm::dot(physics.velocity, front) < speed)
			physics.addForce(front * speed * 5.0f);
		//hitbox.center += front * time * speed;
		
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		if (-glm::dot(physics.velocity, front) < speed)
			physics.addForce(front * -speed * 5.0f);
		//hitbox.center += front * time * -speed;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		hitbox.rotation = Quaternion(up, turnAngle * time) * hitbox.rotation;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		hitbox.rotation = Quaternion(up, -turnAngle * time) * hitbox.rotation;
	}
}