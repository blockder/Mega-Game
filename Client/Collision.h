#pragma once
#include"RigidBody.h"
#include"Math.h"

struct Contact
{
	friend class TankBase;
	RigidBody* body;
	RigidBody* other;
	glm::vec3 normal;
	float penetration;
	glm::vec3 relBody;
	glm::vec3 relOther;
	float seperateVelocity;
	float accumulatedNormal;

	Contact() = default;
	Contact(RigidBody* body, RigidBody* other, glm::vec3 normal, float penetration, glm::vec3 point, float u, float c);

	void solveVelocity();
	glm::vec3 solvePenetration();
	float getCorrection();
	void updateSeperateVelocity();
private:
	glm::mat3 contactToWorld;
	glm::mat3 worldToContact;
	float getClosingVelocity();
	float u;
	float c;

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
	void updatePenetrations(RigidBody* r1, RigidBody* r2, glm::vec3 push1, glm::vec3 push2, glm::vec3 pop1, glm::vec3 pop2);
};



class Collision
{
public:
	static std::vector<Contact> globalContacts;

	static void applyCollision();
	static bool inside(RigidBody& r1, RigidBody& r2, float u = 0.5);
	static bool inside(RigidBody* r1, Mesh& mesh1, RigidBody* r2, Mesh& mesh2, bool generateContact, float u = 0.5, float c = 0);
	static bool insideSphere(RigidBody* r, Hitbox& hitbox, glm::vec3 center, float radius, Contact* contact);

private:

	static std::vector<glm::vec3> pointsInsideBody(Mesh& body, Mesh& others);
	static std::vector<glm::vec3> pointsFromEdges(Mesh& body, Mesh& other);
	static std::vector<glm::vec3> findNormals(Mesh& mesh1, Mesh& mesh2);
	static bool SAT(Mesh& body, Mesh& other, glm::vec3& normal, float& penetration);
	static void projectAxis(Mesh& mesh, glm::vec3 axis, float& maxD, float& minD);
	static void generateContacts(RigidBody* body, RigidBody* other, std::vector<glm::vec3>& pointsInside, glm::vec3 normal, float penetration, float u, float c);
	static void sort(std::vector<ContactGroup>& groups);
};