#pragma once
#include"RigidBody.h"
#include"Math.h"

struct Contact
{
	RigidBody* body;
	RigidBody* other;
	glm::vec3 normal;
	float penetration;
	glm::vec3 point;
	float seperateVelocity;
	float accumulatedNormal;

	Contact() = default;
	Contact(RigidBody* body, RigidBody* other, glm::vec3 normal, float penetration, glm::vec3 point)
	{
		this->body = body;
		this->other = other;
		this->normal = normal;
		this->penetration = penetration;
		this->point = point;
		seperateVelocity = 0;
		accumulatedNormal = 0;
		contactToWorld[1] = normal;
		contactToWorld[0] = glm::normalize(glm::cross(normal, glm::vec3(0.3333, -1.333, 3.5)));
		contactToWorld[2] = glm::normalize(glm::cross(normal, contactToWorld[0]));
		worldToContact = glm::inverse(contactToWorld);
	}

	void solveVelocity();
	glm::vec3 solvePenetration();
	float getClosingVelocity();
	float getCorrection();
private:
	glm::mat3 contactToWorld;
	glm::mat3 worldToContact;
 
};

struct ContactGroup
{
	std::vector<Contact> contacts;

	ContactGroup(Contact& firstContact)
	{
		contacts.push_back(firstContact);
	}

	void resolveVelocity();
	void resolvePenetration();
	bool add(Contact& contact);
	void updatePenetrations(RigidBody* r1, RigidBody* r2, glm::vec3 push1, glm::vec3 push2, glm::vec3 pointOfPush);
};


class Collision
{
public:
	static std::vector<Contact> globalContacts;

	static void applyCollision();
	static bool inside(RigidBody& r1, RigidBody& r2);
	static bool inside(RigidBody& r, Mesh& mesh);

private:

	static std::vector<glm::vec3> pointsInsideBody(Mesh& body, Mesh& others);
	static std::vector<glm::vec3> pointsFromEdges(Mesh& body, Mesh& other);
	static std::vector<glm::vec3> findNormals(Mesh& mesh1, Mesh& mesh2);
	static void projectAxis(Mesh& mesh, glm::vec3 axis, float& maxD, float& minD);
	static bool SAT(Mesh& body, Mesh& other, glm::vec3& normal, float& penetration);
	static void generateContacts(RigidBody& body, RigidBody& other, Mesh& bodyMesh, std::vector<glm::vec3>& pointsInside, glm::vec3 normal);
	static void sort(std::vector<ContactGroup>& groups);
};