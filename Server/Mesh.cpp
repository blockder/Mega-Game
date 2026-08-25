#include "Mesh.h"
#include"MyCompiler.h"
#include"EngineMath.h"
#include<sstream>
#include<iostream>

Mesh::Mesh()
{
	center = glm::vec3(0);
	rotation = Quaternion();
	scale = glm::vec3(1);
}
Mesh::Mesh(glm::vec3 center, float width, float height, float depth)
{
	this->center = center;
	rotation = Quaternion();
	scale = glm::vec3(width, height, depth);
	createHitBox(1, 1, 1);
}

Mesh::Mesh(const char* modelFile) : Mesh()
{
	loadMesh(modelFile);
}
void Mesh::loadMesh(const char* modelFile)
{
	//check if file is valid
	std::ifstream file(modelFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << modelFile << std::endl;
		return;
	}

	//go through line by line and generate vertices 
	std::vector<glm::vec3> normals;
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
		{
			points.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));
		}
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			//triangle 1
			vertices.push_back(readFace(splitLine[1], normals, points));
			vertices.push_back(readFace(splitLine[2], normals, points));
			vertices.push_back(readFace(splitLine[3], normals, points));
			if (splitLine.size() == 5)
			{

				//triangle 2
				vertices.push_back(readFace(splitLine[1], normals, points));
				vertices.push_back(readFace(splitLine[3], normals, points));
				vertices.push_back(readFace(splitLine[4], normals, points));
			}
		}
	}
}

Vertex Mesh::readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec3>& points)
{
	std::vector<std::string> v_vn = MyCompiler::splitLine(face, "/");
	glm::vec3 v = points[std::stoi(v_vn[0]) - 1];
	glm::vec3 vn = normals[std::stoi(v_vn[2]) - 1];
	return Vertex(v, vn);
}

std::vector<Mesh> Mesh::loadMeshes(const char* modelFile, const char* transformFile)
{
	//get transforms 
	std::vector<TransformMesh> transforms = getTransforms(transformFile);

	std::vector<Mesh> meshes;

	//check if file is valid
	std::ifstream file(modelFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << modelFile << std::endl;
		return meshes;
	}

	//go through line by line and generate vertices 
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> points;
	Mesh currentMesh;
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
		{
			glm::vec3 point(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3]));
			points.push_back(point);
			currentMesh.points.push_back(point);
		}
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			//triangle 1
			currentMesh.vertices.push_back(readFace(splitLine[1], normals, points));
			currentMesh.vertices.push_back(readFace(splitLine[2], normals, points));
			currentMesh.vertices.push_back(readFace(splitLine[3], normals, points));
			if (splitLine.size() == 5)
			{

				//triangle 2
				currentMesh.vertices.push_back(readFace(splitLine[1], normals, points));
				currentMesh.vertices.push_back(readFace(splitLine[3], normals, points));
				currentMesh.vertices.push_back(readFace(splitLine[4], normals, points));
			}
		}

		//insert model
		if (firstWord == "o")
		{
			meshes.push_back(currentMesh);
			currentMesh = Mesh();
			std::string name = splitLine[1];

			//set transform
			for (TransformMesh& t : transforms)
			{
				if (t.name == name)
				{
					currentMesh.center = t.position;
					currentMesh.rotation = Quaternion(t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w);
					currentMesh.scale = t.scale;
					break;
				}
			}
		}

	}
	//insert last model
	meshes.push_back(currentMesh);

	//erase first model
	meshes.erase(meshes.begin());

	return meshes;
}

std::vector<TransformMesh> Mesh::getTransforms(const char* sourceFile)
{
	std::vector<TransformMesh> transforms;
	//check if file is valid
	std::ifstream file(sourceFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << sourceFile << std::endl;
		return transforms;
	}

	TransformMesh currentTransform;

	std::string substring;
	while (MyCompiler::search(file, file.tellg(), '\"', '\"', substring))
	{
		if (substring == "name")
		{
			transforms.push_back(currentTransform);
			currentTransform = TransformMesh();
			MyCompiler::search(file, file.tellg(), '\"', '\"', currentTransform.name);
		}
		if (substring == "position")
		{
			std::string positionStr;
			MyCompiler::search(file, file.tellg(), '[', ']', positionStr);
			std::vector<std::string> splitPosition = MyCompiler::splitLine(positionStr, ",");
			currentTransform.position.x = std::stof(splitPosition[0]);
			currentTransform.position.z = -std::stof(splitPosition[1]);
			currentTransform.position.y = std::stof(splitPosition[2]);
		}
		if (substring == "scale")
		{
			std::string scaleStr;
			MyCompiler::search(file, file.tellg(), '[', ']', scaleStr);
			std::vector<std::string> splitScale = MyCompiler::splitLine(scaleStr, ",");
			currentTransform.scale.x = std::stof(splitScale[0]);
			currentTransform.scale.z = std::stof(splitScale[1]);
			currentTransform.scale.y = std::stof(splitScale[2]);
		}
		if (substring == "rotation")
		{
			std::string rotationStr;
			MyCompiler::search(file, file.tellg(), '[', ']', rotationStr);
			std::vector<std::string> splitRotation = MyCompiler::splitLine(rotationStr, ",");
			currentTransform.rotation.x = std::stof(splitRotation[0]);
			currentTransform.rotation.y = std::stof(splitRotation[1]);
			currentTransform.rotation.w = -std::stof(splitRotation[2]);
			currentTransform.rotation.z = std::stof(splitRotation[3]);
		}
		substring.clear();

	}
	//add last transform
	transforms.push_back(currentTransform);

	//remove first transform
	transforms.erase(transforms.begin());

	return transforms;
}

void Mesh::createHitBox(float width, float height, float depth)
{
	//points
	glm::vec3 lbd(-width, -height, -depth);
	glm::vec3 ltd(-width, -height, depth);
	glm::vec3 rtd(width, -height, depth);
	glm::vec3 rbd(width, -height, -depth);
	glm::vec3 lbu(-width, height, -depth);
	glm::vec3 ltu(-width, height, depth);
	glm::vec3 rtu(width, height, depth);
	glm::vec3 rbu(width, height, -depth);
	points.push_back(lbd);
	points.push_back(ltd);
	points.push_back(rtd);
	points.push_back(rbd);
	points.push_back(lbu);
	points.push_back(ltu);
	points.push_back(rtu);
	points.push_back(rbu);

	//front
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 0, -1)));

	vertices.push_back(Vertex(rbu, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0, -1)));

	//back
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1)));

	//left
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(lbd, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0)));

	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(ltu, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0)));

	//right
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0)));

	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0)));

	//top
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0)));

	//buttom
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0)));

	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0)));

}

glm::vec3 Mesh::worldSpace(glm::vec3 point)
{
	return rotation.rotate(point * scale) + center;
}

float Mesh::getRadious()
{
	float radious = 0;
	for (glm::vec3& point : points)
	{
		radious = glm::max(radious, glm::length(point * scale));
	}
	return radious;
}

glm::vec3 Mesh::getNormal(int vertex)
{
	glm::vec3 normal = vertices[vertex].normal;
	normal /= scale;
	normal = rotation.rotate(normal);
	normal = glm::normalize(normal);
	return normal;
}

bool Mesh::touchRay(glm::vec3 loc, glm::vec3 ray, glm::vec3& hit)
{
	
	float minDistance = glm::distance(loc, center) + getRadious() + 999;
	bool touch = false;
	for (int i = 0; i < vertices.size() / 3; i++)
	{
		glm::vec3 t1 = worldSpace(vertices[i * 3].pos);
		glm::vec3 t2 = worldSpace(vertices[i * 3 + 1].pos);
		glm::vec3 t3 = worldSpace(vertices[i * 3 + 2].pos);

		glm::vec3 currentHit;
		if (Math::interTriangle(t1, t2, t3, loc, ray, currentHit))
		{
			float distance = glm::distance(loc, currentHit);
			if (distance < minDistance && glm::dot(currentHit - loc, ray) > 0)
			{
				touch = true;
				minDistance = distance;
				hit = currentHit;
			}
		}
	}
	return touch;
}
bool Mesh::inside(Mesh& other)
{
	//early check
	if (glm::distance(center, other.center) > getRadious() + other.getRadious())
		return false;

	//SAT 
	std::vector<glm::vec3> axises = findNormals(*this, other);

	for (glm::vec3& axis : axises)
	{
		float bmax, bmin, omax, omin;
		this->projectAxis(axis, bmax, bmin);
		other.projectAxis(axis, omax, omin);

		float d1 = bmax - omin;
		float d2 = omax - bmin;

		//return if fine one axis with seperation
		if (d1 < 0 || d2 < 0)
			return false;

	}
	return true;
	
}
std::vector<glm::vec3> Mesh::findNormals(Mesh& mesh1, Mesh& mesh2)
{
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> normals1;
	std::vector<glm::vec3> normals2;
	for (int i = 0; i < mesh1.vertices.size() / 3; i++)
	{
		glm::vec3 bodyNormal = mesh1.rotation.rotate(mesh1.vertices[i * 3].normal);
		bool exist = false;
		for (glm::vec3& normal : normals1)
		{
			if (normal * normal == bodyNormal * bodyNormal)
			{
				exist = true;
				break;
			}
		}
		if (!exist)
			normals1.push_back(bodyNormal);
	}
	for (int i = 0; i < mesh2.vertices.size() / 3; i++)
	{
		glm::vec3 bodyNormal = mesh2.rotation.rotate(mesh2.vertices[i * 3].normal);
		bool exist = false;
		for (glm::vec3& normal : normals2)
		{
			if (normal * normal == bodyNormal * bodyNormal)
			{
				exist = true;
				break;
			}
		}
		if (!exist)
			normals2.push_back(bodyNormal);
	}


	//delete duplicates for both
	for (int i = 0; i < normals1.size(); i++)
	{
		for (int k = 0; k < normals2.size(); k++)
		{
			if(normals2[k] * normals2[k] == normals1[i] * normals1[i])
			{
				normals2.erase(normals2.begin() + k);
				k--;
			}
		}
	}

	//add to everything
	normals.insert(normals.end(), normals1.begin(), normals1.end());
	normals.insert(normals.end(), normals2.begin(), normals2.end());

	//add cross product
	for (glm::vec3& bodyNormal : normals1)
	{
		for (glm::vec3& otherNormal : normals2)
		{
			glm::vec3 newNormal = glm::cross(bodyNormal, otherNormal);
			if (glm::length(newNormal) > 0.01f)
			{
				newNormal = glm::normalize(newNormal);
				normals.push_back(newNormal);
			}
		}
	}

	return normals;
}
void Mesh::projectAxis(glm::vec3 axis, float& max, float& min)
{
	max = min = glm::dot(axis, worldSpace(points[0]));
	for (glm::vec3& point : points)
	{
		float projection = glm::dot(axis, worldSpace(point));
		max = std::max(max, projection);
		min = std::min(min, projection);
	}
}