#pragma once
#include"Mesh.h"


class Camera;
class Model;


class Hitbox : public Mesh
{
public:
	float width;
	float height;
	float depth;

	Hitbox() = default;
	Hitbox(glm::vec3 pos, float width, float height, float depth, const char* textureFile);
	Hitbox(const Model& model);
	void draw(Shader& shaderProgram, Camera& camera);

private:
	void createHitBox();
};

