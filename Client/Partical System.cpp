#include"Partical System.h"
#include"EngineMath.h"
using namespace ParticalSystem;
#include<chrono>
#include"Camera.h"
#include<glm/gtc/type_ptr.hpp>


Emission::Emission(glm::vec3 loc, glm::vec3 direction, bool localTransform, float perSec, int burst, float minR, float maxR, bool glow, Properties properties)
{
	//initialize parameters
	this->loc = loc;
	this->direction = glm::normalize(direction);
	this->rotation = Quaternion(glm::vec3(0, 0, -1),  this->direction);
	this->prop = properties;
	this->minR = minR;
	this->maxR = maxR;
	this->burst = burst;
	this->spawnRate = Timer(20.0 / perSec - 1);
	this->glow = glow;
	this->localTransform = localTransform;
	shape = Square(loc, 1, 1, prop.texture);
	particals.reserve(maxParticalsCount);
	pss.reserve(maxParticalsCount);

	//opengl setup
	//create VAO, and VBO
	glCreateVertexArrays(1, &VAO);
	glCreateBuffers(1, &particalVBO);

	//allocate storage for partical VBO
	glNamedBufferData(particalVBO, sizeof(ParticalState) * maxParticalsCount, NULL, GL_DYNAMIC_DRAW);

	//connect VBOs to VAO
	glVertexArrayVertexBuffer(VAO, 0, shape.VBO, 0, sizeof(Vertex)); 
	glVertexArrayVertexBuffer(VAO, 1, particalVBO, 0, sizeof(ParticalState)); 

	//set VAO layouts
	glEnableVertexArrayAttrib(VAO, 0);													//positions
	glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, (GLuint)0);

	glEnableVertexArrayAttrib(VAO, 1);													//normals
	glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, (GLuint)3 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 2);													//texCoord
	glVertexArrayAttribFormat(VAO, 2, 2, GL_FLOAT, GL_FALSE, (GLuint)6 * sizeof(float));
	
	//partiacal VBO
	glEnableVertexArrayAttrib(VAO, 3);													//pos
	glVertexArrayAttribFormat(VAO, 3, 3, GL_FLOAT, GL_FALSE, (GLuint)0 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 4);													//rotation 0
	glVertexArrayAttribFormat(VAO, 4, 4, GL_FLOAT, GL_FALSE, (GLuint)3 * sizeof(float));
	glEnableVertexArrayAttrib(VAO, 5);													//rotation 1
	glVertexArrayAttribFormat(VAO, 5, 4, GL_FLOAT, GL_FALSE, (GLuint)7 * sizeof(float));
	glEnableVertexArrayAttrib(VAO, 6);													//rotation 2
	glVertexArrayAttribFormat(VAO, 6, 4, GL_FLOAT, GL_FALSE, (GLuint)11 * sizeof(float));
	glEnableVertexArrayAttrib(VAO, 7);													//rotation 3
	glVertexArrayAttribFormat(VAO, 7, 4, GL_FLOAT, GL_FALSE, (GLuint)15 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 8);													//color
	glVertexArrayAttribFormat(VAO, 8, 3, GL_FLOAT, GL_FALSE, (GLuint)19 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 9);													//uv offset
	glVertexArrayAttribFormat(VAO, 9, 2, GL_FLOAT, GL_FALSE, (GLuint)22 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 10);													//scale
	glVertexArrayAttribFormat(VAO, 10, 1, GL_FLOAT, GL_FALSE, (GLuint)24 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 11);													//opacity
	glVertexArrayAttribFormat(VAO, 11, 1, GL_FLOAT, GL_FALSE, (GLuint)25 * sizeof(float));
	
	//set partical VBO to instancing
	glVertexArrayBindingDivisor(VAO, 1, 1);


	//assign layouts to buffer  
	glVertexArrayAttribBinding(VAO, 0, 0);
	glVertexArrayAttribBinding(VAO, 1, 0);
	glVertexArrayAttribBinding(VAO, 2, 0);
	glVertexArrayAttribBinding(VAO, 3, 1);
	glVertexArrayAttribBinding(VAO, 4, 1);
	glVertexArrayAttribBinding(VAO, 5, 1);
	glVertexArrayAttribBinding(VAO, 6, 1);
	glVertexArrayAttribBinding(VAO, 7, 1);
	glVertexArrayAttribBinding(VAO, 8, 1);
	glVertexArrayAttribBinding(VAO, 9, 1);
	glVertexArrayAttribBinding(VAO, 10, 1);
	glVertexArrayAttribBinding(VAO, 11, 1);

}

ParticalSystem::Emission::Emission(const Emission& other) : Emission(other.loc, other.direction, other.localTransform, 0, other.burst, other.minR, other.maxR, other.glow, other.prop)
{
	this->spawnRate = other.spawnRate;
}

void ParticalSystem::Emission::setDirection(Quaternion& rotation)
{
	this->rotation = rotation;
	direction = rotation.rotate(glm::vec3(0, 0, -1));
}

void Emission::integrate(float time)
{
	for(int i=0; i< particals.size(); i++)
	{
		particals[i].integrate(time);
		if (particals[i].life.time == 0)
		{
			particals[i] = std::move(particals.back());
			particals.pop_back();
			i--;
		}
	}
	
	//update pss
	pss.clear();
	for (Partical& partical : particals)
	{
		pss.push_back(partical.ps);
		if (localTransform)
		{
			glm::vec3& localPos = pss.back().pos;
			localPos = rotation.rotate(localPos) + loc;
		}
			
	}

	updateParticalVBO();
}

void Emission::spawn()
{
	if (spawnRate.step())
		return;
	spawnRate.reset();

	
	//spawn partical
	for (int i = 0; i < burst; i++)
	{
		//location
		glm::vec3 location = loc;
		if (localTransform)
			location = glm::vec3(0);

		//set roation
		Quaternion particalRotation;
		if (prop.randomRotation)
		{
			float angle = (std::rand() % (randAmount + 1) - randAmount / 2) * 2.0f / randAmount * 3;
			particalRotation = Quaternion(glm::vec3(0,0,1), angle);
		}

		//set UV
		float UVscale = 1.0 / prop.texGrid;
		float UVx = std::rand() % prop.texGrid * UVscale;
		float UVy = std::rand() % prop.texGrid * UVscale;
		glm::vec2 UVOffset(UVx, UVy);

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

		glm::vec3 velocity = glm::normalize(glm::vec3(vx, vy, -forward));
		if (!localTransform)
		{
			velocity = rotation.rotate(velocity);
		}
		

		//create partical
		particals.emplace_back(prop.lifeTime, location, velocity, particalRotation, UVOffset, prop.speed, prop.color, prop.fade, prop.scale);

	}
	
}

void Emission::draw(Shader& particalShader, Camera& camera)
{
	if(glow) glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	particalShader.Active();

	glBindVertexArray(VAO);

	int textureUnit = 0;
	glBindTextureUnit(textureUnit, shape.getTexture());

	//send texture to shader
	glUniform1i(glGetUniformLocation(particalShader.id, "texUnit"), textureUnit);

	//send projection matrix to shader
	glUniformMatrix4fv(glGetUniformLocation(particalShader.id, "projection"), 1, GL_FALSE, glm::value_ptr(camera.projection));

	//send view matrix to shader
	glm::mat4 view = glm::mat4(camera.inverseRotation) * camera.movement;
	glUniformMatrix4fv(glGetUniformLocation(particalShader.id, "view"), 1, GL_FALSE, glm::value_ptr(view));

	//send face camera
	int faceCamBool = 0;
	if (prop.faceCamera) faceCamBool = 1;
	glUniform1i(glGetUniformLocation(particalShader.id, "faceCamera"), faceCamBool);

	//send UV scale
	glUniform1f(glGetUniformLocation(particalShader.id, "UVScale"), 1.0 / prop.texGrid);
	
	//draw call
	glDrawArraysInstanced(GL_TRIANGLES, 0, shape.vertices.size(), pss.size());

	//unbind VAO and texture
	glBindVertexArray(0);
	glBindTextureUnit(textureUnit, 0);
	
	
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void ParticalSystem::Emission::updateParticalVBO()
{
	//load partical VBO
	glNamedBufferSubData(particalVBO, 0, sizeof(ParticalState) * pss.size(), pss.data());
}
