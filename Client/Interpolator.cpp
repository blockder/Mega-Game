#include "Interpolator.h"
#include<iostream>

Interpolator::Interpolator()
{
	t = 0;
	valueSize = 0;
}
Interpolator::Interpolator(float start, float end) : Interpolator()
{
	valueSize = 1;
	addValue(start, 0);
	addValue(end, 1);
	
}
Interpolator::Interpolator(glm::vec3 start, glm::vec3 end) : Interpolator()
{
	valueSize = 3;
	addValue(start, 0);
	addValue(end, 1);
}
Interpolator::Interpolator(Quaternion start, Quaternion end) : Interpolator()
{
	valueSize = 4;
	addValue(makeArray(start), 0);
	addValue(makeArray(end), 1);
}
Interpolator::Interpolator(glm::mat3 start, glm::mat3 end) : Interpolator()
{
	valueSize = 9;
	addValue(makeArray(start), 0);
	addValue(makeArray(end), 1);
}

void Interpolator::addValue(std::vector<float> value, float t)
{
	//insert position to array
	value.insert(value.begin(), t);

	//find where to insert
	bool inside = false;
	for (int i = 0; i < values.size(); i++)
	{
		if (t < values[i][0])
		{
			values.insert(values.begin() + i, value);
			inside = true;
			break;
		}
	}
	if(!inside)
	{
		values.push_back(value); 
		inside = true;
	}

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
	std::vector<float> output;
	output.reserve(valueSize);

	//set t
	t = glm::clamp(t, 0.0f, 1.0f);

	//find start and end values
	int i = 0;
	for (; i < values.size()-1; i++)
	{
		if (t < values[i][0])
			break;
	}
	std::vector<float>& start = values[i - 1];
	std::vector<float>& end = values[i];

	//interpolate
	//adjust t
	t = (t - start[0]) / (end[0] - start[0]);
	for (int i = 1; i < valueSize + 1; i++)
	{
		output.emplace_back(end[i] * t + start[i] * (1 - t));
	}
	return output;
}

void Interpolator::addValue(float value, float t)
{
	addValue(std::vector<float>{ value }, t);
}

void Interpolator::addValue(glm::vec3 value, float t)
{
	addValue(makeArray(value), t);
}



std::vector<float> Interpolator::makeArray(glm::vec3 vec)
{
	std::vector<float> array;
	array.push_back(vec.x);
	array.push_back(vec.y);
	array.push_back(vec.z);
	return array;
}

std::vector<float> Interpolator::makeArray(Quaternion quat)
{
	std::vector<float> array;
	array.push_back(quat.w);
	array.push_back(quat.i);
	array.push_back(quat.j);
	array.push_back(quat.k);
	return array;
}

std::vector<float> Interpolator::makeArray(glm::mat3 mat)
{
	std::vector<float> array;
	array.push_back(mat[0].x);
	array.push_back(mat[0].y);
	array.push_back(mat[0].z);
	array.push_back(mat[1].x);
	array.push_back(mat[1].y);
	array.push_back(mat[1].z);
	array.push_back(mat[2].x);
	array.push_back(mat[2].y);
	array.push_back(mat[2].z);
	return array;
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


