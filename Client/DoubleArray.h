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
	if (i == 0)
		throw std::out_of_range("index 0 is not allowed");

	//positive
	if (i > 0)
	{
		if (positive.size() < i)
			positive.resize(i);
		return positive[i - 1];
	}

	//negative
	if (negative.size() < -i)
		negative.resize(-i);
	return negative[-(i + 1)];
}