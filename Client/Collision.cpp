#include"Collision.h"
#include"Math.h"

std::vector<Contact> Collision::globalContacts;

void Collision::applyCollision()
{
	//generate contacts
	

	std::vector<ContactGroup> groups;
	sort(groups);

	//solve velocities
	for (ContactGroup& cg : groups)
	{
		cg.resolveVelocity();
	}


	for (ContactGroup& cg : groups)
	{
		cg.resolvePenetration();

	}

	//delete contacts
	globalContacts.clear();
}

float maxRadious(RigidBody& r);
bool Collision::inside(RigidBody& r1, RigidBody& r2)
{
	//sphere check
	float radious1 = maxRadious(r1);
	float radious2 = maxRadious(r2);
	float distance = glm::distance(r1.geometry->center, r2.geometry->center);
	if (distance > radious1 + radious2)
		return false;

	//find normal and penetration
	float penetration;
	glm::vec3 normal;
	if (!SAT(r1, r2, normal, penetration))
		return false;

	//Math::print(normal, "normal");
	//Math::print(penetration, "penetration");

	//find points inside r1 and r2
	std::vector<glm::vec3> insideR1 = pointsInsideBody(r1, r2);
	std::vector<glm::vec3> insideR2 = pointsInsideBody(r2, r1);
	if (insideR1.empty()) insideR1 = pointsFromEdges(r1, r2);
	if (insideR2.empty()) insideR2 = pointsFromEdges(r2, r1);

	//check if there are contact points
	if (insideR1.empty() && insideR2.empty())
		return false;
	
	//generate contacts
	generateContacts(r1, r2, insideR1, normal);
	generateContacts(r2, r1, insideR2, -normal);
	return true;
}


void Collision::sort(std::vector<ContactGroup>& groups)
{
	//sorts each contact into a contact group
	for (Contact& contact : globalContacts)
	{
		bool foundGroup = false;
		for (ContactGroup& group : groups)
		{
			if (group.add(contact))
			{
				foundGroup = true;
				break;
			}
		}
		if (foundGroup) continue;

		//if didn't find a group create a new group
		groups.push_back(ContactGroup(contact));
	}
}



float maxRadious(RigidBody& r)
{
	//in local space
	float maxR = 0;
	for (glm::vec3& point : r.geometry->points)
	{
		maxR = std::max(maxR, glm::length(point));
	}
	return maxR;
}

std::vector<glm::vec3> Collision::pointsInsideBody(RigidBody& body, RigidBody& other)
{
	Mesh& m = *body.geometry;
	Mesh& m2 = *other.geometry;

	//get points in world space of other
	std::vector<glm::vec3> points;
	for (glm::vec3& point : m2.points)
	{
		points.push_back(m2.worldSpace(point));
	}

	//for each face
	for (int i = 0; i < m.vertices.size() / 3; i++)
	{
		glm::vec3 p = m.worldSpace(m.vertices[i * 3].pos);
		glm::vec3 normal = m.rotation.rotate(m.vertices[i * 3].normal);
		for (int k=0; k< points.size(); k++)
		{
			if (Math::planeDistance(p, normal, points[k]) > 0)
			{
				points.erase(points.begin() + k);
				k--;
			}
		}
		if (points.size() == 0)
			break;
	}
	return points;

}
std::vector<glm::vec3> Collision::pointsFromEdges(RigidBody& body, RigidBody& other)
{
	std::vector<glm::vec3> points;
	Mesh& m = *body.geometry;
	Mesh& m2 = *other.geometry;

	//for each face
	for (int i = 0; i < m.vertices.size() / 3; i++)
	{
		glm::vec3 t1 = m.worldSpace(m.vertices[i * 3].pos);
		glm::vec3 t2 = m.worldSpace(m.vertices[i * 3 + 1].pos);
		glm::vec3 t3 = m.worldSpace(m.vertices[i * 3 + 2].pos);

		//each triangle of r2
		for (int k = 0; k < m2.vertices.size() / 3; k++)
		{
			glm::vec3 p1 = m2.worldSpace(m2.vertices[k*3].pos);
			glm::vec3 p2 = m2.worldSpace(m2.vertices[k*3 + 1].pos);
			glm::vec3 p3 = m2.worldSpace(m2.vertices[k*3 + 2].pos);
			
			//add intersection point of edges with face
			glm::vec3 inter;
			if (Math::insideTriangle(t1, t2, t3, p1, p2, inter))
				points.push_back(inter);
			if (Math::insideTriangle(t1, t2, t3, p2, p3, inter))
				points.push_back(inter);
			if (Math::insideTriangle(t1, t2, t3, p3, p1, inter))
				points.push_back(inter);
		}
	}
	return points;
}





bool Collision::SAT(RigidBody& body, RigidBody& other, glm::vec3& finalNormal, float& finalPenetration)
{
	Mesh& m = *body.geometry;
	Mesh& m2 = *other.geometry;

	//find all axis
	std::vector<glm::vec3> axises = findNormals(m, m2);
	
	//project on each axis and find smallest pentration
	float minDistance = 999;
	for (glm::vec3& axis : axises)
	{
		float bmax, bmin, omax, omin;
		projectAxis(m, axis, bmax, bmin);
		projectAxis(m2, axis, omax, omin);

		float d1 = bmax - omin;
		float d2 = omax - bmin;

		//return if fine one axis with seperation
		if (d1 < 0 || d2 < 0)
			return false;

		//determine normal and penetration
		float penetration;
		glm::vec3 normal;
		if (d2 > d1)
			normal = axis;
		else
			normal = -axis;
		penetration = std::min(d1, d2);

		//see if smallest penetration
		if (penetration < minDistance)
		{
			minDistance = penetration;
			finalNormal = normal;
			finalPenetration = penetration;
		}
	}
	return true;
}

void Collision::generateContacts(RigidBody& body, RigidBody& other, std::vector<glm::vec3>& pointsInside, glm::vec3 normal)
{
	for (glm::vec3& point : pointsInside)
	{
		//find penetration
		float bmax, bmin;
		projectAxis(*body.geometry, normal, bmax, bmin);
		float pp = glm::dot(point, normal);
		float penetration = std::max(0.0f, bmax - pp);

		globalContacts.push_back(Contact(&body, &other, normal, penetration, point));
	}
}



std::vector<glm::vec3> Collision::findNormals(Mesh& mesh1, Mesh& mesh2)
{
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> normals1;
	std::vector<glm::vec3> normals2;
	for (int i = 0; i < mesh1.vertices.size() / 3; i++)
	{
		glm::vec3 bodyNormal = mesh1.rotation.rotate(mesh1.vertices[i * 3].normal);
		bool exist = false;
		for (glm::vec3& normal : normals1)
		{
			if (std::abs(glm::dot(normal, bodyNormal)) == 1)
			{
				exist = true;
				break;
			}
		}
		if(!exist)
		normals1.push_back(bodyNormal);
	}
	for (int i = 0; i < mesh2.vertices.size() / 3; i++)
	{
		glm::vec3 bodyNormal = mesh2.rotation.rotate(mesh2.vertices[i * 3].normal);
		bool exist = false;
		for (glm::vec3& normal : normals2)
		{
			if (std::abs(glm::dot(normal, bodyNormal)) == 1)
			{
				exist = true;
				break;
			}
		}
		if (!exist)
			normals2.push_back(bodyNormal);
	}

	
	//delete duplicates for both
	for (int i = 0; i < normals1.size(); i++)
	{
		for (int k = 0; k < normals2.size(); k++)
		{
			if (std::abs(glm::dot(normals2[k], normals1[i])) == 1)
			{
				normals2.erase(normals2.begin() + k);
				k--;
			}
		}
	}
	
	//add to everything
	normals.insert(normals.end(), normals1.begin(), normals1.end());
	normals.insert(normals.end(), normals2.begin(), normals2.end());

	//add cross product
	for (glm::vec3& bodyNormal : normals1)
	{
		for (glm::vec3& otherNormal : normals2)
		{
			glm::vec3 newNormal = glm::cross(bodyNormal, otherNormal);
			if (glm::length(newNormal) > 0.01f)
			{
				newNormal = glm::normalize(newNormal);
				normals.push_back(newNormal);
			}
		}
	}
	
	return normals;
}

void Collision::projectAxis(Mesh& mesh, glm::vec3 axis, float& max, float& min)
{
	max = min = glm::dot(axis, mesh.worldSpace(mesh.points[0]));
	for (glm::vec3& point : mesh.points)
	{
		float projection = glm::dot(axis, mesh.worldSpace(point));
		max = std::max(max, projection);
		min = std::min(min, projection);
	}
}

bool ContactGroup::add(Contact& contact)
{
	//try to find a contact that points to the same object
	for (Contact& gContact : contacts)
	{
		if (gContact.body == contact.body || gContact.body == contact.other || gContact.other == contact.body || gContact.other == contact.other)
		{
			contacts.push_back(contact);
			return true;
		}
	}
	return false;
}

void ContactGroup::resolveVelocity()
{
	float c = 0;
	//update seperating velocity
	for (Contact& contact : contacts)
	{
		contact.seperateVelocity = -c * contact.getClosingVelocity();
	}

	int iteration = 0;
	while(iteration < 10 )
	{
		//find max closing velocity
		int contactI = -1;
		float maxCorrection = 0;
		for (int i = 0; i < contacts.size(); i++)
		{
			float correction = std::abs(contacts[i].getCorrection());
			if (correction > maxCorrection)
			{
				maxCorrection = correction;
				contactI = i;
			}
			
		}
		if (contactI == -1)
			break;
		
		//solve velocity for point found
		contacts[contactI].solveVelocity();
		iteration++;
	}
}

void ContactGroup::resolvePenetration()
{
	int iteration = 0;
	while (iteration < 10 )
	{

		float maxPenetration = 0;
		int contactI = -1;

		//find max penetration
		for (int i = 0; i < contacts.size(); i++)
		{
	
			if (contacts[i].penetration > maxPenetration)
			{
				maxPenetration = contacts[i].penetration;
				contactI = i;
			}
		}
		if (contactI == -1)
			break;
		
		//solve penetration 
		Contact& contact = contacts[contactI];

		glm::vec3 otherPush = contact.solvePenetration();

		//update all penetrations
		updatePenetrations(contact.body, contact.other, -otherPush, otherPush, contact.point);
		
		//update center and rotation for both bodies
		contact.other->applyPush(otherPush, contact.point);
		contact.body->applyPush(-otherPush, contact.point);
		iteration++;	
	}
}


void ContactGroup::updatePenetrations(RigidBody* r1, RigidBody* r2, glm::vec3 push1, glm::vec3 push2, glm::vec3 pointOfPush)
{
	int contactNum = 0;
	for (Contact& contact : contacts)
	{
		glm::vec3 otherMovement = glm::vec3(0);
		glm::vec3 bodyMovement = glm::vec3(0);

		//calculate pBody and pOther
		if (contact.body == r1)
		{
			bodyMovement = r1->pushImpact(push1, pointOfPush, contact.point);
		}
		if (contact.body == r2)
		{
			bodyMovement = r2->pushImpact(push2, pointOfPush, contact.point);
		}
		if (contact.other == r1)
		{
			otherMovement = r1->pushImpact(push1, pointOfPush, contact.point);
		}
		if (contact.other == r2)
		{
			otherMovement = r2->pushImpact(push2, pointOfPush, contact.point);
		}

		//update penetration
		contact.penetration += glm::dot(contact.normal, bodyMovement - otherMovement);
		contactNum++;
	}
}
glm::vec3 Contact::solvePenetration()
{
	float unitPushImpact = glm::dot(normal, other->pushImpact(normal, point, point) + body->pushImpact(normal, point, point));
	float pushLength = penetration / unitPushImpact;

	float PushImpact = glm::dot(normal, other->pushImpact(normal * pushLength, point, point) + body->pushImpact(normal * pushLength, point, point));
	//return push for Other
	return normal * pushLength;
}

void Contact::solveVelocity()
{
	 float u = 0.2;
	glm::vec3 relVelocity = other->getVelocity(point) - body->getVelocity(point);
	float closingVelocity = glm::dot(normal, relVelocity);
	float correction = -std::min(accumulatedNormal, closingVelocity - seperateVelocity);
	accumulatedNormal += correction;
	glm::vec3 vPlanar = relVelocity - normal * closingVelocity;
	glm::vec3 deltaRelNormal = correction * normal;
	glm::vec3 deltaRelTangent = -vPlanar;

	if (correction == 0)
		return;

	//calculate matrix from imupulse to deltaRelVelocity
	glm::mat3 impulseToVel;
	impulseToVel[0] = other->impulseImpact(glm::vec3(1, 0, 0), point) + body->impulseImpact(glm::vec3(1, 0, 0), point);
	impulseToVel[1] = other->impulseImpact(glm::vec3(0, 1, 0), point) + body->impulseImpact(glm::vec3(0, 1, 0), point);
	impulseToVel[2] = other->impulseImpact(glm::vec3(0, 0, 1), point) + body->impulseImpact(glm::vec3(0, 0, 1), point);

	//inverse matrix
	glm::mat3 velToImpulse = glm::inverse(impulseToVel);

	//find impulse
	glm::vec3 impulseNormal = velToImpulse * deltaRelNormal;
	glm::vec3 impulseTangent = velToImpulse * deltaRelTangent;

	//apply normal impulse to rigid bodies
	other->applyImpulse(impulseNormal, point);
	body->applyImpulse(-impulseNormal, point);

	//friction
	if (glm::length(impulseTangent) > u * glm::length(impulseNormal))
	{
		impulseTangent = glm::normalize(impulseTangent) * u * glm::length(impulseNormal);
	}
	//apply tangent impulse to rigid bodies
	other->applyImpulse(impulseTangent, point);
	body->applyImpulse(-impulseTangent, point);

	//Math::print(relVelocity, "relVelocity");
	//Math::print(deltaRelVelocity, "deltaRelVelocity");
	//Math::print(impulse, "impulse");
	//Math::print(point, "point");
	//Math::print(other->impulseImpact(impulse, point), "impulseImpact");
	//Math::print(other->getVelocity(point) - body->getVelocity(point), "seperating velocity");
}

float Contact::getClosingVelocity()
{
	glm::vec3 bodyVel = body->getVelocity(point);
	glm::vec3 otherVel = other->getVelocity(point);
	return glm::dot(normal, otherVel - bodyVel);
}

float Contact::getCorrection()
{
	float closingVelocity = getClosingVelocity();
	return -std::min(accumulatedNormal, closingVelocity - seperateVelocity);
}




