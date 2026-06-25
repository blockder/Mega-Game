#include"Hitbox.h"
#include"Camera.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>

Hitbox::Hitbox(glm::vec3 pos, float width, float height, float depth, const char* textureFile) : Mesh(textureFile)
{
	this->center = pos;
	this->width = width;
	this->height = height;
	this->depth = depth;

	

	createHitBox();
}



void Hitbox::createHitBox()
{
	//points
	glm::vec3 lbd(-width, -height, -depth);
	glm::vec3 ltd(-width, -height, depth);
	glm::vec3 rtd(width, -height, depth);
	glm::vec3 rbd(width, -height, -depth);
	glm::vec3 lbu(-width, height, -depth);
	glm::vec3 ltu(-width, height, depth);
	glm::vec3 rtu(width, height, depth);
	glm::vec3 rbu(width, height, -depth);
	points.push_back(lbd);
	points.push_back(ltd);
	points.push_back(rtd);
	points.push_back(rbd);
	points.push_back(lbu);
	points.push_back(ltu);
	points.push_back(rtu);
	points.push_back(rbu);
	
	//front
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0 ,-1), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, 0 ,-1), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 0 ,-1), glm::vec3(1), glm::vec2(1, 1)));

	vertices.push_back(Vertex(rbu, glm::vec3(0, 0 ,-1), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 0 ,-1), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0 ,-1), glm::vec3(1), glm::vec2(0, 0)));

	//back
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 1)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 0)));

	//left
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(lbd, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(1, 1)));

	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(0, 0)));

	//right
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(0, 1)));

	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(rtu, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(1, 0)));

	//top
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(1, 1)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(0, 0)));

	//buttom
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(0, 1)));

	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(1, 0)));

	loadVBO();
}

void Hitbox::draw(Shader& shaderProgram, Camera& camera)
{
	shaderProgram.Active();

	//send camera matrix
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "camera"), 1, GL_FALSE, glm::value_ptr(camera.getMatrix()));

	//send camera location
	glUniform3fv(glGetUniformLocation(shaderProgram.id, "cameraLoc"), 1, glm::value_ptr(camera.location));

	Mesh::draw(shaderProgram);
}