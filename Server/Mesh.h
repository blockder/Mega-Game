#pragma once
#include<EngineMath.h>
#include"Quaternion.h"
#include"Vertex.h"
#include"TransformMesh.h"

class Mesh
{
public:
	glm::vec3 center;
	Quaternion rotation;
	glm::vec3 scale;

	//mesh
	std::vector<Vertex> vertices;
	std::vector<glm::vec3> points;

	Mesh();
	Mesh(glm::vec3 center, float width, float height, float depth);
	Mesh(const char* modelFile);
	static std::vector<Mesh> loadMeshes(const char* modelFile, const char* transformFile);
	glm::vec3 worldSpace(glm::vec3 point);

	float getRadious();
	bool touchRay(glm::vec3 loc, glm::vec3 ray, glm::vec3& hit);
	bool inside(Mesh& other);
private:
	void createHitBox(float width, float height, float depth);
	void loadMesh(const char* modelFile);
	static Vertex readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec3>& points);
	static std::vector<TransformMesh> getTransforms(const char* file);
	static std::vector<glm::vec3> findNormals(Mesh& mesh1, Mesh& mesh2);
	void projectAxis(glm::vec3 axis, float& max, float& min);
	glm::vec3 getNormal(int vertex);
};