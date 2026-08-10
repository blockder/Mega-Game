#include "Interpolator.h"
#include<iostream>

Interpolator::Interpolator()
{
	t = 0;
	size = 0;
}
Interpolator::Interpolator(float start, float end) : Interpolator()
{
	size = 1;
	this->start.push_back(start);
	this->end.push_back(end);
}

Interpolator::Interpolator(glm::vec3 start, glm::vec3 end) : Interpolator()
{
	size = 3;
	setArray(this->start, start);
	setArray(this->end, end);
}
Interpolator::Interpolator(Quaternion start, Quaternion end) : Interpolator()
{
	size = 4;
	setArray(this->start, start);
	setArray(this->end, end);
}

Interpolator::Interpolator(glm::mat3 start, glm::mat3 end) : Interpolator()
{
	size = 9;
	setArray(this->start, start);
	setArray(this->end, end);
}

std::vector<float> Interpolator::interpolate(float step)
{
	//set t
	t += step;
	if (t > 1)
		t = 1;

	//interpolate
	return lerp(t);
}

std::vector<float> Interpolator::lerp(float t)
{
	std::vector<float> state;

	//set t
	t = glm::clamp(t, 0.0f, 1.0f);

	//interpolate
	for (int i = 0; i < size; i++)
	{
		state.push_back(end[i] * t + start[i] * (1 - t));
	}
	return state;
}

void Interpolator::setArray(std::vector<float>& array, glm::vec3 vec)
{
	array.clear();
	array.push_back(vec.x);
	array.push_back(vec.y);
	array.push_back(vec.z);
}

void Interpolator::setArray(std::vector<float>& array, Quaternion quat)
{
	array.clear();
	array.push_back(quat.w);
	array.push_back(quat.i);
	array.push_back(quat.j);
	array.push_back(quat.k);
}

void Interpolator::setArray(std::vector<float>& array, glm::mat3 mat)
{
	array.clear();
	array.push_back(mat[0].x);
	array.push_back(mat[0].y);
	array.push_back(mat[0].z);
	array.push_back(mat[1].x);
	array.push_back(mat[1].y);
	array.push_back(mat[1].z);
	array.push_back(mat[2].x);
	array.push_back(mat[2].y);
	array.push_back(mat[2].z);
}

glm::vec3 Interpolator::toVec(std::vector<float> array)
{
	if(array.size() == 3)
		return glm::vec3(array[0], array[1], array[2]);
	std::cout << "can't convery array to vec3" << std::endl;
	return glm::vec3(0);
}

Quaternion Interpolator::toQuat(std::vector<float> array)
{
	if (array.size() == 4)
		return Quaternion(array[0], array[1], array[2], array[3]);
	std::cout << "can't convery array to quaternion" << std::endl;
	return Quaternion();
}

glm::mat3 Interpolator::toMat3(std::vector<float> array)
{
	if (array.size() == 9)
		return glm::mat3(array[0], array[1], array[2],
			array[3], array[4], array[5],
			array[6], array[7], array[8]);
	std::cout << "can't convery array to mat3" << std::endl;
	return glm::mat3();
}


