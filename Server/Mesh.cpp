#include "Mesh.h"

Mesh::Mesh(glm::vec3 center, float width, float height, float depth)
{
	this->center = center;
	rotation = Quaternion();
	scale = glm::vec3(width, height, depth);
	createHitBox(width, height, depth);
}

void Mesh::createHitBox(float width, float height, float depth)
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
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 0, -1)));

	vertices.push_back(Vertex(rbu, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 0, -1)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0, -1)));

	//back
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 0, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1)));

	//left
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(lbd, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0)));

	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(ltu, glm::vec3(-1, 0, 0)));
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0)));

	//right
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0)));

	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(1, 0, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0)));

	//top
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 1, 0)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0)));

	//buttom
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0)));

	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, -1, 0)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0)));

}
