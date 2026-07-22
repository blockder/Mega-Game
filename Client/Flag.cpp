#include"Flag.h"
#include"Camera.h"
#include"EngineMath.h"

Flag::Flag(Hitbox hitbox, Square model, Packet::Team team, glm::vec3 base)
{
	this->hitbox = hitbox;
	this->model = model;
	this->team = team;
	this->base = base;
	teamScore = 0;
	holder = -1;
	stolen = false;
}

void Flag::draw(Shader& shaderProgram, Camera& camera)
{
	//make model face the camera
	glm::vec3 toCamera = camera.location - model.center;
	Quaternion rotation(glm::vec3(0, 0, 1), glm::vec3(toCamera.x, 0, toCamera.z));

	model.rotation = rotation;

	model.draw(shaderProgram, camera);
}