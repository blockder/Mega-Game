#pragma once
#include<EngineMath.h>
#include"Quaternion.h"
#include"Vertex.h"
#include"TransformMesh.h"

namespace JSON { class Value; };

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
	Mesh(const char* gltf, const char* bin);
	Mesh(std::vector<glm::vec3>& points, std::vector<glm::vec3>& normals, std::vector<uint16_t>& indices);
	static std::vector<Mesh> loadMeshes(const char* modelFile, const char* transformFile);
	static std::vector<Mesh> load_glTF(const char* gltf, const char* bin);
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

	//gltf
	template<typename T>
	static std::vector<T> readAccessor(JSON::Value& value, std::ifstream& bin, int accessor);
	static void transformModels(JSON::Value& value, std::vector<Mesh>& models);
};