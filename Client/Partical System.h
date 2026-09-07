#pragma once
#include"Partical.h"
#include"Square.h"

namespace ParticalSystem
{
	struct Properties
	{
		int lifeTime;
		bool randomRotation;
		Interpolator color;
		Interpolator fade;
		Interpolator scale;
		Interpolator speed;
		bool faceCamera;
		int texGrid;
	};

class Emission
{
public:
	glm::vec3 loc;
	glm::vec3 direction;
	Properties prop;
	Square shape;

	Emission() = default;
	Emission(glm::vec3 loc, glm::vec3 direction, const char* texture, float perSec, int burst, float minR, float maxR, bool glow, Properties properties);

	void integrate(float time);
	void spawn();
	void draw(Shader& partical, Camera& camera);

private:
	//parameters
	Timer spawnRate;
	unsigned int burst;
	float minR;
	float maxR;
	int randAmount = 20;
	bool glow;
	size_t maxParticalsCount = 1000;

	//particals
	std::vector<Partical> particals;
	std::vector<ParticalState> pss;
	void updateParticalVBO();

	//openGl
	GLuint VAO;
	GLuint particalVBO;

};

}