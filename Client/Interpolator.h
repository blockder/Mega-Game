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
	Interpolator(glm::mat3 start, glm::mat3 end);
	Interpolator(float start, float end);

	std::vector<float> interpolate(float step);
	std::vector<float> lerp(float t);

	static void setArray(std::vector<float>& array, glm::vec3 vec);
	static void setArray(std::vector<float>& array, Quaternion quat);
	static void setArray(std::vector<float>& array, glm::mat3 mat);
	static glm::vec3 toVec(std::vector<float> array);
	static Quaternion toQuat(std::vector<float> array);
	static glm::mat3 toMat3(std::vector<float> array);
};


