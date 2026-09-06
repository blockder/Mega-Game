#pragma once
#include"Partical.h"
#include"Interpolator.h"
#include"Timer.h"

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
		GLuint texture;
		int texGrid;
	};
class Emission
{
public:
	glm::vec3 loc;
	glm::vec3 direction;
	std::vector<Partical> particals;
	Properties prop;
	Emission() = default;
	Emission(glm::vec3 loc, glm::vec3 direction, float perSec, int burst, float minR, float maxR, bool glow, Properties properties);

	void integrate(float time);
	void spawn();
	void draw(Shader& partical, Camera& camera);

private:
	Timer spawnRate;
	unsigned int burst;
	float minR;
	float maxR;
	int randAmount = 20;
	bool glow;
};

}