#pragma once
#include"DoubleArray.h"
#include"Hitbox.h"

struct sphere
{
	glm::vec3 center;
	float radious;

	sphere(Hitbox& hitbox);

	bool touch(sphere& other);

	void getChunks(float chunkSize, int& minX, int& maxX, int& minY, int& maxY, int& minZ, int& maxZ);
};



class Grid
{
public:
	float chunkSize;

	Grid() = default;
	Grid(float chunkSize);
	void insert(std::vector<Hitbox>& list);
	void insert(Hitbox& hitbox, int listIndex);

	std::vector<int> getData(Hitbox& hitbox);

private:
	doubleArray<doubleArray<doubleArray<std::vector<int>>>> grid;

	void addData(std::vector<int>& data, std::vector<bool>& indication, std::vector<int>& newData);
};

