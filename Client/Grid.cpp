#include"Grid.h"
#include"Math.h"
#include"Mesh.h"
#include"Model.h"
#include"Hitbox.h"

sphere::sphere(Mesh& mesh)
{
	center = mesh.center;
	for (glm::vec3& point : mesh.points)
	{
		radious = std::max(radious, glm::length(point * mesh.scale));
	}
}

bool sphere::touch(sphere& other)
{
	return glm::distance(center, other.center) < radious + other.radious;
}
int roundUp(float num)
{
	if (num > 0)
		return (int)(num + 1);
	return (int)(num - 1);
}
void sphere::getChunks(float chunkSize, int& minX, int& maxX, int& minY, int& maxY, int& minZ, int& maxZ)
{
	minX = roundUp((center.x - radious) / chunkSize);
	maxX = roundUp((center.x + radious) / chunkSize);
	minY = roundUp((center.y - radious) / chunkSize);
	maxY = roundUp((center.y + radious) / chunkSize);
	minZ = roundUp((center.z - radious) / chunkSize);
	maxZ = roundUp((center.z + radious) / chunkSize);
}
Grid::Grid(float chunkSize)
{
	this->chunkSize = chunkSize;
}
void Grid::insert(std::vector<Model>& list)
{
	for (int i = 0; i < list.size(); i++)
	{
		insert(list[i], i);
	}
}
void Grid::insert(Mesh& hitbox, int listIndex)
{
	sphere boundingBox(hitbox);
	int minX, maxX, minY, maxY, minZ, maxZ;
	boundingBox.getChunks(chunkSize, minX, maxX, minY, maxY, minZ, maxZ);

	//insert in x
	for (int x = minX; x <= maxX; x++)
	{
		if (x == 0)continue;
		//insert in y
		for (int y = minY; y <= maxY; y++)
		{
			if (y == 0)continue;
			//insert in z
			for (int z = minZ; z <= maxZ; z++)
			{
				if (z == 0)continue;
				grid[x][y][z].push_back(listIndex);
			}
		}
	}
}

std::vector<int> Grid::getData(Mesh& hitbox)
{
	std::vector<int> result;
	std::vector<bool> indication;
	sphere boundingBox(hitbox);
	int minX, maxX, minY, maxY, minZ, maxZ;
	boundingBox.getChunks(chunkSize, minX, maxX, minY, maxY, minZ, maxZ);

	int cminX = std::max(minX, -(int)grid.negative.size());
	int cmaxX = std::min(maxX, (int)grid.positive.size());
	for (int x = cminX; x <= cmaxX; x++)
	{
		if (x == 0)continue;
		int cminY = std::max(minY, -(int)grid[x].negative.size());
		int cmaxY = std::min(maxY, (int)grid[x].positive.size());
		for (int y = cminY; y <= cmaxY; y++)
		{
			if (y == 0)continue;
			int cminZ = std::max(minZ, -(int)grid[x][y].negative.size());
			int cmaxZ = std::min(maxZ, (int)grid[x][y].positive.size());
			for (int z = cminZ; z <= cmaxZ; z++)
			{
				if (z == 0)continue;
				addData(result, indication, grid[x][y][z]);
			}
		}
	}
	return result;
}

void Grid::addData(std::vector<int>& data, std::vector<bool>& indication, std::vector<int>& newData)
{
	for (int& newIndex : newData)
	{
		//resize indication
		if ((int)indication.size()-1 < newIndex)
		{
			indication.resize(newIndex + 1, false);
		}

		//don't add same object
		if (indication[newIndex])
			continue;
		
		indication[newIndex] = true;
		data.push_back(newIndex);
	}
}
