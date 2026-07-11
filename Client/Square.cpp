#include"Square.h"

Square::Square(glm::vec2 center, float width, float height, const char* texture) : Mesh(texture)
{
	this->center = glm::vec3(center, 0);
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

void Square::draw(Shader& shaderProgram)
{
	Mesh::draw(shaderProgram);
}