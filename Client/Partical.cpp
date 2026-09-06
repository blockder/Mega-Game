#include"Partical.h"
#include"Camera.h"
#include<glm/gtc/type_ptr.hpp>
#include"EngineMath.h"

Partical::Partical(glm::vec3 center, float width, float height, GLuint texture)
{
	this->pos = center;
	square = Square(center, width, height, texture);
}

void Partical::setAnimation(int lifeTime, glm::vec3 velocity, Interpolator speed, Interpolator color, Interpolator opacity, Interpolator scale)
{
	this->lifeTime = Timer(lifeTime);
	this->velocity = velocity;
	this->damping = damping;
	this->color = color;
	this->opacity = opacity;
	this->scale = scale;
	this->speed = speed;

	this->color.t = 0;
	this->opacity.t = 0;
	this->scale.t = 0;
	this->speed.t = 0;
}

void Partical::setPos(glm::vec3 pos)
{
	this->pos = pos;
	square.center = pos;
}


void Partical::draw(Shader& shaderProgram, Camera& camera, bool faceCamera)
{	
	//shaderProgram.Active();

	//send faceCamera
	unsigned int faceBool = 0;
	if (faceCamera) faceBool = 1;
	glUniform1i(glGetUniformLocation(shaderProgram.id, "faceCamera"), faceBool);

	//send view
	glm::mat4 view = glm::mat4(camera.inverseRotation) * camera.movement;
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "view"), 1, GL_FALSE, glm::value_ptr(view));

	//send projection
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "projection"), 1, GL_FALSE, glm::value_ptr(camera.projection));
	

	square.Mesh::draw(shaderProgram);
	
	
}

void Partical::integrate(float time)
{
	lifeTime.step();

	//pos
	setPos(pos + time * velocity);


	//velocity
	float currentSpeed =  speed.interpolate(1.0 / lifeTime.duration)[0];
	velocity *= currentSpeed / (glm::length(velocity) + 0.001);

	//color
	glm::vec3 currentColor = Interpolator::toVec(color.interpolate(1.0 / lifeTime.duration));
	square.setColor(currentColor);

	//opacity
	float currentOpacity = opacity.interpolate(1.0 / lifeTime.duration)[0];
	square.setOpacity(currentOpacity);

	//scale
	float curretnScale = scale.interpolate(1.0 / lifeTime.duration)[0];
	square.setScale(curretnScale, curretnScale);
}