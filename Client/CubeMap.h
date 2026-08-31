#pragma once
#include"Mesh.h"

class Camera;

class CubeMap : public Mesh
{
public:
	CubeMap() = default;
	CubeMap(glm::vec3 center, float scale, const char* right, const char* left, const char* top,
		const char* bottom, const char* front, const char* back);

	void draw(Shader& shaderProgram, Camera& camera);
	void drawSkyBox(Shader& shaderProgram, Camera& camera);
private:
	void loadTexture(const char* right, const char* left, const char* top,
		const char* bottom, const char* front, const char* back);
	void createHitBox();
};