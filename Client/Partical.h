#pragma once
#include"Interpolator.h"
#include"Timer.h"

struct ParticalState
{
	glm::vec3 pos;
	glm::mat4 rotation;
	glm::vec3 color;
	glm::vec2 UVOffset;
	float scale;
	float opacity;

	ParticalState() = default;
	ParticalState(glm::vec3 pos, glm::mat4 rotation, glm::vec3 color, glm::vec2 UVOffset, float scale, float opacity)
		:pos(pos), rotation(rotation), color(color), UVOffset(UVOffset), scale(scale), opacity(opacity) {}
};

class Partical
{
public:
	glm::vec3 pos;
	glm::vec3 velocity;
	Timer life;
	ParticalState ps;

	Partical() = default;
	Partical(int lifeTime, glm::vec3 loc, glm::vec3 velocity, Quaternion rotation, glm::vec2 UVOffset,
		Interpolator speed, Interpolator color, Interpolator opacity, Interpolator scale);

	void integrate(float time);

private:

	//animation
	Interpolator color;
	Interpolator opacity;
	Interpolator scale;
	Interpolator speed;

	//state
	float currentSpeed;

};