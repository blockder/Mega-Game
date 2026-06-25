#pragma once
#include"Mesh.h"
#include<string>

class Camera;

class Model : public Mesh
{
public:
	
	Model() = default;
	Model(const char* texture);
	Model(const char* file, const char* texture);
	static std::vector<Model> loadModels(const char* file, const char* texture);

	void draw(Shader& shaderProgram, Camera& camera);
private:
	void loadModel(const char* file);
	static std::vector<std::string> split(std::string line, std::string delimiter);
	static Vertex readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points);
	
};