#include"Partical.h"
#include"Camera.h"
#include<glm/gtc/type_ptr.hpp>

Partical::Partical(glm::vec3 center, float width, float height, const char* texture)
{
	this->pos = center;
	square = Square(center, width, height, texture);
}

void Partical::setPos(glm::vec3 pos)
{
	this->pos = pos;
	square.center = pos;
}
void Partical::draw(Shader& shaderProgram, Camera& camera)
{
	//calculate center of partical in view space
	glm::vec3 centerView = glm::inverse(camera.rotation) * (square.center - camera.location);

	//calculate camera movement and projection
	Camera temp = camera;
	temp.rotation = glm::mat3(1);
	temp.location = square.center - centerView;

	square.draw(shaderProgram, temp);
}