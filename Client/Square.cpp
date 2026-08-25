#include"Square.h"
#include"Camera.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>

Square::Square(glm::vec3 center, float width, float height, const char* texture) : Mesh(texture)
{
	this->center = center;
	setScale(width, height);

	createSquare();

	loadVBO();
}

Square::Square(glm::vec3 center, float width, float height, GLuint texture) : Mesh(texture)
{
	this->center = center;
	this->width = width;
	this->height = height;
	this->scale = glm::vec3(width, height, 0);

	createSquare();

	loadVBO();
}

void Square::createSquare()
{
	glm::vec3 tl(-1, 1, 0);
	glm::vec3 tr(1, 1, 0);
	glm::vec3 br(1, -1, 0);
	glm::vec3 bl(-1, -1, 0);

	//points
	points.push_back(tl);
	points.push_back(tr);
	points.push_back(br);
	points.push_back(bl);

	//triangle1
	vertices.push_back(Vertex(tl, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(tr, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(br, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 0)));

	//triangle2
	vertices.push_back(Vertex(br, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(bl, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(tl, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 1)));
}

void Square::draw(Shader& shaderProgram, float aspectRatio)
{
	glDepthFunc(GL_ALWAYS);
	shaderProgram.Active();

	//send aspectRatio
	glUniform1f(glGetUniformLocation(shaderProgram.id, "aspectRatio"), 1/aspectRatio);

	Mesh::draw(shaderProgram);
	glDepthFunc(GL_LESS);
}
void Square::draw(Shader& shaderProgram, Camera& camera)
{
	shaderProgram.Active();

	//send camera matrix
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "camera"), 1, GL_FALSE, glm::value_ptr(camera.getMatrix()));

	//send camera location
	glUniform3fv(glGetUniformLocation(shaderProgram.id, "cameraLoc"), 1, glm::value_ptr(camera.location));

	Mesh::draw(shaderProgram);
}

bool Square::inside(glm::vec2 point)
{
	bool xRange = point.x < center.x + width && point.x > center.x - width;
	bool yRange = point.y < center.y + height && point.y > center.y - height;
	return xRange && yRange;
}

void Square::setScale(float width, float height)
{
	this->width = width;
	this->height = height;
	this->scale = glm::vec3(width, height, 0);
}
