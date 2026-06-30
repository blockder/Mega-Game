#pragma once
#include"DoubleArray.h"
#include<glm/glm.hpp>
class Mesh;
class Model;
class Hitbox;

struct sphere
{
	glm::vec3 center;
	float radious;

	sphere(Mesh& mesh);

	bool touch(sphere& other);

	void getChunks(float chunkSize, int& minX, int& maxX, int& minY, int& maxY, int& minZ, int& maxZ);
};



class Grid
{
public:
	float chunkSize;

	Grid() = default;
	Grid(float chunkSize);
	void insert(std::vector<Model>& list);
	void insert(Mesh& hitbox, int listIndex);

	std::vector<int> getData(Mesh& hitbox);

private:
	doubleArray<doubleArray<doubleArray<std::vector<int>>>> grid;

	void addData(std::vector<int>& data, std::vector<bool>& indication, std::vector<int>& newData);
};

