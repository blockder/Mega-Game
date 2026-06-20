#include"Collision.h"
#include"Math.h"

std::vector<Contact> Collision::globalContacts;

void Collision::applyCollision()
{
	//generate contacts
	

	//solve velocities
	std::vector<ContactGroup> velGroups;
	sort(velGroups, Group::velocity);
	for (ContactGroup& cg : velGroups)
	{
		cg.resolveVelocity();
	}

	//solve penetration
	std::vector<ContactGroup> penGroups;

	//dupe contacts 
	int n = globalContacts.size();
	for (int i = 0; i < n; i++)
	{
		Contact& contact = globalContacts[i];
		globalContacts.push_back(Contact(contact.other, contact.body, -contact.normal, contact.penetration, contact.bodyPoints));
	}
	sort(penGroups, Group::penetration);
	for (ContactGroup& cg : penGroups)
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

	Math::print(normal, "normal");
	Math::print(penetration, "penetration");

	//find points inside r1 and r2
	std::vector<glm::vec3> insideR1 = pointsInsideBody(r1, r2);
	std::vector<glm::vec3> insideR2 = pointsInsideBody(r2, r1);
	if (insideR1.empty()) insideR1 = pointsFromEdges(r1, r2);
	if (insideR2.empty()) insideR2 = pointsFromEdges(r2, r1);
	std::vector<glm::vec3> allPoints = insideR1;
	allPoints.insert(allPoints.end(), insideR2.begin(), insideR2.end());

	//check if there are contact points
	if (insideR1.empty() && insideR2.empty())
		return false;
	
	globalContacts.push_back(Contact(&r1, &r2, normal, penetration, allPoints));
	return true;
}


void Collision::sort(std::vector<ContactGroup>& groups, Group groupType)
{
	//sorts each contact into a contact group
	for (Contact& contact : globalContacts)
	{
		bool foundGroup = false;
		for (ContactGroup& group : groups)
		{
			if (group.add(contact, groupType))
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



bool Collision::findBestContact(RigidBody& r, std::vector<glm::vec3>& points, glm::vec3& normal, float& penetration)
{
	if (points.empty())
		return false;
	bool goodContact = true;

	//find face with minimal distance
	float minDistance = 999;
	for (int i = 0; i < r.geometry->vertices.size() / 3; i++)
	{
		float innerDistance = 0;
		glm::vec3 planeP = r.geometry->worldSpace(r.geometry->vertices[i * 3].pos);
		glm::vec3 faceNormal = r.geometry->rotation.rotate(r.geometry->vertices[i * 3].normal);

		//find max distance form face
		for (glm::vec3& point : points)
		{
			innerDistance = std::max(innerDistance, -Math::planeDistance(planeP, faceNormal, point));
		}
	
		//if too close to each other
		if (std::abs(innerDistance - minDistance) < 0.1f && glm::dot(faceNormal, normal) < 0.9f)
		{
			goodContact = false;
			continue;
		}

		//update normal and penetration
		if (innerDistance < minDistance)
		{
			minDistance = innerDistance;
			normal = faceNormal;
			penetration = minDistance;
			goodContact = true;
		}
	}
	//genious
	if (!goodContact && penetration < 0.1f)
		penetration = 0.0f;
	return goodContact;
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

bool ContactGroup::add(Contact& contact, Group groupType)
{
	//try to find a contact that points to the same object
	if (groupType == Group::penetration)
	{
		//insert by order
		for(Contact& gContact : contacts)
		{
			if (gContact.body == contact.body)
			{
				contacts.push_back(contact);
				return true;
			}
		}
		return false;
	}
	if (groupType == Group::velocity)
	{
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
		
	return false;
}

void ContactGroup::resolveVelocity()
{
	//update seperating velocity
	for (Contact& contact : contacts)
		contact.setSeperateVelocity();

	int iteration = 0;
	float maxCorrection = 1;
	while(iteration < 10 && maxCorrection > 0.03f)
	{
		//find max closing velocity
		int contactI, pointI = -1;
		maxCorrection = 0;
		for (int i = 0; i < contacts.size(); i++)
		{
			for (int k = 0; k < contacts[i].bodyPoints.size(); k++)
			{
				float seperatingVelocity = contacts[i].seperateVelocity[k];
				float closingVelocity = contacts[i].getClosingVelocity(k);
				float accumulatedNormal = contacts[i].accumulatedNormal[k];
				float correction = std::abs(-std::min(accumulatedNormal, closingVelocity - seperatingVelocity));
				if (correction > maxCorrection)
				{
					maxCorrection = correction;
					contactI = i;
					pointI = k;
				}
			}
		}
		if (pointI == -1)
		{
			iteration++;
			break;
		}
		
		
		//solve velocity for point found
		contacts[contactI].solveVelocity(pointI);
		iteration++;
	}
	
}

void ContactGroup::resolvePenetration()
{
	for (int i=0; i< contacts.size(); i++)
	{
		//solve penetration
		contacts[i].penetration /= contacts.size();
		contacts[i].solvePenetration();
			
		//update penetration for other contacts
		for (int k = i + 1; k < contacts.size(); k++)
		{
			float newPenetration = contacts[k].penetration - contacts[i].penetration * glm::dot(contacts[i].normal, contacts[k].normal);
			contacts[k].penetration = std::max(0.0f, newPenetration);
		}
	}
}

void Contact::solveVelocity(int pointI)
{
	 float u = 0.2;
	glm::vec3 point = bodyPoints[pointI];
	glm::vec3 relVelocity = other->getVelocity(point) - body->getVelocity(point);
	float closingVelocity = glm::dot(normal, relVelocity);
	float correction = -std::min(accumulatedNormal[pointI], closingVelocity - seperateVelocity[pointI]);
	accumulatedNormal[pointI] += correction;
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

void Contact::solvePenetration()
{
	float dx = penetration / (1 + other->inverseMass/body->inverseMass);
	body->geometry->center += -normal * dx;
}

float Contact::getClosingVelocity(int pointI)
{
	glm::vec3 point = bodyPoints[pointI];
	glm::vec3 bodyVel = body->getVelocity(point);
	glm::vec3 otherVel = other->getVelocity(point);
	return glm::dot(normal, otherVel - bodyVel);
}

void Contact::setSeperateVelocity()
{
	float c = 0;
	for (int i = 0; i < bodyPoints.size(); i++)
	{
		float closingVelocity = getClosingVelocity(i);
		seperateVelocity[i] = -c * closingVelocity;
		//if (closingVelocity > 0)
		//{
		//	//delete point
		//	bodyPoints.erase(bodyPoints.begin() + i);
		//	seperateVelocity.erase(seperateVelocity.begin() + i);
		//	accumulatedNormal.erase(accumulatedNormal.begin() + i);
		//	i--;
		//}
	}
}
