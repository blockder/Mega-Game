#include"Partical System.h"
#include"EngineMath.h"
using namespace ParticalSystem;
#include<chrono>
#include"Camera.h"


Emission::Emission(glm::vec3 loc, glm::vec3 direction, float perSec, int burst, float minR, float maxR, bool glow, Properties properties)
{
	this->loc = loc;
	this->direction = glm::normalize(direction);
	this->prop = properties;
	this->minR = minR;
	this->maxR = maxR;
	this->burst = burst;
	this->spawnRate = Timer(20.0 / perSec - 1);
	this->glow = glow;
	particals.reserve(1000);
	
}

void Emission::integrate(float time)
{
	for(int i=0; i< particals.size(); i++)
	{
		particals[i].integrate(time);
		if (particals[i].lifeTime.time == 0)
		{
			particals[i] = std::move(particals.back());
			particals.pop_back();
			i--;
		}
	}
	
}

void Emission::spawn()
{
	if (spawnRate.step())
		return;
	spawnRate.reset();

	
	//spawn partical
	for (int i = 0; i < burst; i++)
	{
		Partical partical(loc, prop.scale.values[0][1], prop.scale.values[0][1], prop.texture);

		//set roation
		if (prop.randomRotation)
		{
			float rotation = (std::rand() % (randAmount + 1) - randAmount / 2) * 2.0f / randAmount * 3;
			partical.square.rotation = Quaternion(glm::vec3(0,0,1), rotation);
		}

		//set UV
		float UVscale = 1.0 / prop.texGrid;
		float UVx = std::rand() % prop.texGrid * UVscale;
		float UVy = std::rand() % prop.texGrid * UVscale;
		partical.square.setUV(glm::vec2(UVscale, UVscale), glm::vec2(UVx, UVy));

		//calculate velocity
		float forward = 5;
		float vx = (std::rand() % (randAmount + 1) - randAmount / 2) * 2.0f / randAmount * maxR;
		float bigRange = glm::sqrt(maxR * maxR - vx * vx);
		float smallRange = 0;
		if(glm::abs(vx) < minR)
			smallRange = glm::sqrt(minR * minR - vx * vx);
		float vy = (std::rand() % (randAmount + 1) - randAmount / 2) * 2.0f / randAmount * (bigRange - smallRange);
		if (vy > 0)
			vy += smallRange;
		else vy -= smallRange;

		glm::vec3 velocity = glm::normalize(glm::vec3(vx, vy, forward));
		Quaternion rot(glm::vec3(0, 0 ,1), direction);
		velocity = rot.rotate(velocity);
		

		//set animation
		partical.setAnimation(prop.lifeTime, velocity, prop.speed, prop.color, prop.fade, prop.scale);

		particals.push_back(std::move(partical));
	}
	
}

void Emission::draw(Shader& particalShader, Camera& camera)
{

	glDepthMask(GL_FALSE);
	if(glow) glBlendFunc(GL_SRC_ALPHA, GL_ONE);


	//calculate camera
	for (Partical& partical : particals)
	{
		partical.draw(particalShader, camera, prop.faceCamera);
	}
	
	glDepthMask(GL_TRUE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	
	
}
