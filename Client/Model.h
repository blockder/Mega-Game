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
	Model(const Model& other);
	static std::vector<Model> loadModels(const char* file, const char* transformFile, const char* materials);
	static std::vector<Model> loadModels(const char* file, const char* materials);

	void draw(Shader& shaderProgram, Camera& camera);
	void drawOutline(Shader& effect3d, Camera& camera, glm::vec3 color, float thickness, bool depthTest);

	
private:
	std::string textureName;
	void loadModel(const char* file);
	static Vertex readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points);
	static std::vector<TransformMesh> getTransforms(const char* file);
	static std::vector<Material> getMaterials(const char* file);
	
};