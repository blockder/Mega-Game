#include"Partical.h"
#include"Camera.h"
#include<glm/gtc/type_ptr.hpp>
#include"EngineMath.h"

Partical::Partical(int lifeTime, glm::vec3 loc, glm::vec3 velocity, Quaternion rotation, glm::vec2 UVOffset,
	Interpolator speed, Interpolator color, Interpolator opacity, Interpolator scale)
{
	this->pos = loc;
	
	this->life = Timer(lifeTime);
	this->velocity = velocity;
	this->color = color;
	this->opacity = opacity;
	this->scale = scale;
	this->speed = speed;

	this->color.t = 0;
	this->opacity.t = 0;
	this->scale.t = 0;
	this->speed.t = 0;

	currentSpeed = 1;
	ps.UVOffset = UVOffset;
	ps.rotation = rotation.getMatrix();
}




void Partical::integrate(float time)
{
	life.step();

	//pos
	pos += time * velocity * currentSpeed;
	ps.pos = pos;

	//velocity
	currentSpeed = speed.interpolate(1.0 / life.duration)[0];

	//color
	ps.color = Interpolator::toVec(color.interpolate(1.0 / life.duration));

	//opacity
	ps.opacity = opacity.interpolate(1.0 / life.duration)[0];
	

	//scale
	ps.scale = scale.interpolate(1.0 / life.duration)[0];
	
}