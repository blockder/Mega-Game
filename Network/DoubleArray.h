#pragma once
#include<vector>
#include <stdexcept>
template<typename T>
struct doubleArray
{
	std::vector<T> positive;
	std::vector<T> negative;

	T& operator[](int i);
};
template<typename T>
inline T& doubleArray<T>::operator[](int i)
{
	//positive
	if (i >= 0)
	{
		if (positive.size() <= i)
			positive.resize(i + 1);
		return positive[i];
	}

	//negative
	if (negative.size() < -i)
		negative.resize(-i);
	return negative[-(i + 1)];
}