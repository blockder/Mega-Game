#include"Grid.h"
#include"EngineMath.h"


Sphere::Sphere(glm::vec3 center, float radious)
{
	this->center = center;
	this->radious = radious;
}

bool Sphere::touch(Sphere& other)
{
	return glm::distance(center, other.center) < radious + other.radious;
}

void Sphere::getChunks(float chunkSize, int& minX, int& maxX, int& minY, int& maxY, int& minZ, int& maxZ)
{
	minX = Math::roundDown((center.x - radious) / chunkSize);
	maxX = Math::roundDown((center.x + radious) / chunkSize);
	minY = Math::roundDown((center.y - radious) / chunkSize);
	maxY = Math::roundDown((center.y + radious) / chunkSize);
	minZ = Math::roundDown((center.z - radious) / chunkSize);
	maxZ = Math::roundDown((center.z + radious) / chunkSize);
}
Grid::Grid(float chunkSize)
{
	this->chunkSize = chunkSize;
}

void Grid::insert(Sphere& boundingBox, int listIndex)
{
	int minX, maxX, minY, maxY, minZ, maxZ;
	boundingBox.getChunks(chunkSize, minX, maxX, minY, maxY, minZ, maxZ);

	//insert in x
	for (int x = minX; x <= maxX; x++)
	{
		//insert in y
		for (int y = minY; y <= maxY; y++)
		{
			//insert in z
			for (int z = minZ; z <= maxZ; z++)
			{
				grid[x][y][z].push_back(listIndex);
			}
		}
	}
}

std::vector<int> Grid::getData(Sphere& boundingBox)
{
	std::vector<int> result;
	std::vector<bool> indication;
	int minX, maxX, minY, maxY, minZ, maxZ;
	boundingBox.getChunks(chunkSize, minX, maxX, minY, maxY, minZ, maxZ);

	int cminX = std::max(minX, -(int)grid.negative.size());
	int cmaxX = std::min(maxX, int(grid.positive.size() - 1));
	for (int x = cminX; x <= cmaxX; x++)
	{
		int cminY = std::max(minY, -(int)grid[x].negative.size());
		int cmaxY = std::min(maxY, int(grid[x].positive.size() - 1));
		for (int y = cminY; y <= cmaxY; y++)
		{
			int cminZ = std::max(minZ, -(int)grid[x][y].negative.size());
			int cmaxZ = std::min(maxZ, int(grid[x][y].positive.size() - 1));
			for (int z = cminZ; z <= cmaxZ; z++)
			{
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

std::vector<int> Grid::getData(int x, int y, int z)
{
	//check valid x
	if (x >= (int)grid.positive.size() || -x > (int)grid.negative.size())
		return std::vector<int>();

	//check valid y
	if(y >= (int)grid[x].positive.size() || -y > (int)grid[x].negative.size())
		return std::vector<int>();

	//check valid z
	if(z >= (int)grid[x][y].positive.size() || -z > (int)grid[x][y].negative.size())
		return std::vector<int>();

	return grid[x][y][z];
}
std::vector<int> Grid::getData(glm::vec3 chunk)
{
	return getData(Math::roundDown(chunk.x), Math::roundDown(chunk.y), Math::roundDown(chunk.z));
}
