#pragma once
#include"Mesh.h"
#include"TransformMesh.h"


class Camera;

class Model : public Mesh
{
public:
	std::string name;

	Model() = default;
	Model(const char* texture);
	Model(const char* name, const char* file, const char* texture);
	static std::vector<Model> loadModels(const char* file, const char* transformFile, const char* materials);

	void draw(Shader& shaderProgram, Camera& camera);

	void setColor(glm::vec3 color);
private:
	void loadModel(const char* file);
	static std::vector<TransformMesh> getTransforms(const char* file);
	static std::vector<Material> getMaterials(const char* file);
	
};