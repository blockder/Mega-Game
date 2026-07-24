#pragma once
#include<glm/glm.hpp>
#include"Quaternion.h"
#include<vector>

class Interpolator
{
public:
	//t between 0 - 1
	float t;
	size_t size;
	std::vector<float> start;
	std::vector<float> end;

	Interpolator();
	Interpolator(glm::vec3 start, glm::vec3 end);
	Interpolator(Quaternion start, Quaternion end);
	Interpolator(float start, float end);

	std::vector<float> interpolate(float step);
	static glm::vec3 toVec(std::vector<float> array);
	static Quaternion toQuat(std::vector<float> array);
};


