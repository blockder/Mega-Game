#pragma once
#include"RigidBody.h"
#include"Math.h"

struct Contact
{
	RigidBody* body;
	RigidBody* other;
	glm::vec3 normal;
	float penetration;
	std::vector<glm::vec3> bodyPoints;
	std::vector<float> seperateVelocity;
	std::vector<float> accumulatedNormal;

	Contact() = default;
	Contact(RigidBody* body, RigidBody* other, glm::vec3 normal, float penetration, std::vector<glm::vec3>& bodyPoints)
	{
		this->body = body;
		this->other = other;
		this->normal = normal;
		this->penetration = penetration;
		this->bodyPoints = bodyPoints;
		seperateVelocity.assign(bodyPoints.size(), 0);
		accumulatedNormal.assign(bodyPoints.size(), 0);
	}

	void solveVelocity(int pointI);
	void solvePenetration();
	float getClosingVelocity(int pointI);
	void setSeperateVelocity();

 
};
enum Group
{
	penetration, velocity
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
	bool add(Contact& contact, Group groupType);
};


class Collision
{
public:
	static std::vector<Contact> globalContacts;

	static void applyCollision();
	static bool inside(RigidBody& r1, RigidBody& r2);

private:

	static std::vector<glm::vec3> pointsInsideBody(RigidBody& body, RigidBody& other);
	static std::vector<glm::vec3> pointsFromEdges(RigidBody& body, RigidBody& other);
	static bool findBestContact(RigidBody& r, std::vector<glm::vec3>& points, glm::vec3& normal, float& penetration);
	static bool SAT(RigidBody& body, RigidBody& other, glm::vec3& normal, float& penetration);
	static std::vector<glm::vec3> findNormals(Mesh& mesh1, Mesh& mesh2);
	static void projectAxis(Mesh& mesh, glm::vec3 axis, float& maxD, float& minD);
	static void sort(std::vector<ContactGroup>& groups, Group groupType);
};