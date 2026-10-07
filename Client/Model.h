#pragma once
#include"Mesh.h"
#include"TransformMesh.h"

namespace JSON {class Value;}
class Camera;

class Model : public Mesh
{
public:
	std::string name;

	Model() = default;
	Model(const char* texture);
	Model(const char* name, const char* file, const char* texture);
	Model(const char* gltf, const char* bin);
	static std::vector<Model> loadModels(const char* file, const char* transformFile, const char* materials);
	static std::vector<Model> loadModels(const char* file, const char* materials);
	static std::vector<Model> load_glTF(const char* glTF, const char* bin);
	


	void draw(Shader& shaderProgram, Camera& camera);
	void drawOutline(Shader& effect3d, Camera& camera, glm::vec3 color, float thickness, bool depthTest);

	
private:
	void loadModel(const char* file);
	static Vertex readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points);
	static std::vector<TransformMesh> getTransforms(const char* file);
	static std::vector<Material> getMaterials(const char* file);

	//gltf import
	template<typename T>
	static std::vector<T> readAccessor(JSON::Value& value, std::ifstream& bin, int accessor);
	static void transformModels(JSON::Value& value, std::vector<Model>& models);
	static std::vector<Material> loadMaterials(JSON::Value& value);
	Model(std::string name, GLuint texture, 
		std::vector<glm::vec3>& points, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoords, std::vector<uint16_t>& indices);

};