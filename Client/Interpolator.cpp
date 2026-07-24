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
	this->start.push_back(start.x);
	this->start.push_back(start.y);
	this->start.push_back(start.z);
	this->end.push_back(end.x);
	this->end.push_back(end.y);
	this->end.push_back(end.z);
}
Interpolator::Interpolator(Quaternion start, Quaternion end) : Interpolator()
{
	size = 4;
	this->start.push_back(start.w);
	this->start.push_back(start.i);
	this->start.push_back(start.j);
	this->start.push_back(start.k);
	this->end.push_back(end.w);
	this->end.push_back(end.i);
	this->end.push_back(end.j);
	this->end.push_back(end.k);
}

std::vector<float> Interpolator::interpolate(float step)
{
	std::vector<float> state;

	//set t
	t += step;
	if (t > 1)
		t = 1;

	//interpolate
	for (int i = 0; i < size; i++)
	{
		state.push_back(end[i] * t + start[i] * (1 - t));
	}
	return state;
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


