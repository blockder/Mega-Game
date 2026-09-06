#pragma once
#include<glm/glm.hpp>
#include"Quaternion.h"
#include<vector>

class Interpolator
{
public:
	//t between 0 - 1
	float t;
	size_t valueSize;
	std::vector<std::vector<float>> values;

	Interpolator();
	Interpolator(glm::vec3 start, glm::vec3 end);
	Interpolator(Quaternion start, Quaternion end);
	Interpolator(glm::mat3 start, glm::mat3 end);
	Interpolator(float start, float end);

	void addValue(std::vector<float> value, float t);
	

	std::vector<float> interpolate(float step);
	std::vector<float> lerp(float t);

	//for lazy like me
	void addValue(float value, float t);
	void addValue(glm::vec3 value, float t);

	static std::vector<float> makeArray(glm::vec3 vec);
	static std::vector<float> makeArray(Quaternion quat);
	static std::vector<float> makeArray(glm::mat3 mat);
	
	static glm::vec3 toVec(std::vector<float> array);
	static Quaternion toQuat(std::vector<float> array);
	static glm::mat3 toMat3(std::vector<float> array);
};


