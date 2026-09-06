#pragma once
#include"Square.h"
#include"Interpolator.h"
#include"Timer.h"

class Partical
{
public:
	Square square;
	glm::vec3 pos;
	glm::vec3 velocity;
	Timer lifeTime;

	Partical() = default;
	Partical(glm::vec3 center, float width, float height, GLuint texture);
	void setAnimation(int lifeTime, glm::vec3 velocity, Interpolator speed, Interpolator color, Interpolator opacity, Interpolator scale);

	void draw(Shader& shaderProgram, Camera& camera, bool faceCamera);
	void setPos(glm::vec3 pos);

	void integrate(float time);
private:
	float damping;
	//animation
	Interpolator color;
	Interpolator opacity;
	Interpolator scale;
	Interpolator speed;

};