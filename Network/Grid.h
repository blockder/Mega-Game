#pragma once
#include"DoubleArray.h"
#include<glm/glm.hpp>


struct Sphere
{
	glm::vec3 center;
	float radious;

	Sphere(glm::vec3 center, float radious);

	bool touch(Sphere& other);

	void getChunks(float chunkSize, int& minX, int& maxX, int& minY, int& maxY, int& minZ, int& maxZ);
};



class Grid
{
public:
	float chunkSize;

	Grid() = default;
	Grid(float chunkSize);
	void insert(Sphere& boundingBox, int listIndex);

	std::vector<int> getData(Sphere& boundingBox);
	std::vector<int> getData(int x, int y, int z);
	std::vector<int> getData(glm::vec3 chunk);

private:
	doubleArray<doubleArray<doubleArray<std::vector<int>>>> grid;

	void addData(std::vector<int>& data, std::vector<bool>& indication, std::vector<int>& newData);
};

