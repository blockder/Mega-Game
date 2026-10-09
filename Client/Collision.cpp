#include"Collision.h"
#include "EngineMath.h"

std::vector<Contact> Collision::globalContacts;
RigidBody emptyBody(glm::vec3(0), 0.0f, std::vector<Collider*>(), false);


void Collision::applyCollision()
{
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


bool Collision::inside(RigidBody* r1, Mesh& mesh1, RigidBody* r2, Mesh& mesh2, bool generateContact, float u, float c)
{
	//sphere check
	float radious1 = mesh1.getRadious();
	float radious2 = mesh2.getRadious();
	float distance = glm::distance(mesh1.center, mesh2.center);
	if (distance > radious1 + radious2)
		return false;


	//find normal and penetration
	float penetration;
	glm::vec3 normal;
	if (!SAT(mesh1, mesh2, normal, penetration))
		return false;
	
	if (!generateContact)
		return true;

	//find points inside r1 and r2
	std::vector<glm::vec3> insideM1 = pointsInsideBody(mesh1, mesh2);
	std::vector<glm::vec3> insideM2 = pointsInsideBody(mesh2, mesh1);
	if (insideM1.empty()) insideM1 = pointsFromEdges(mesh1, mesh2);
	if (insideM2.empty()) insideM2 = pointsFromEdges(mesh2, mesh1);

	//check if there are contact points
	if (insideM1.empty() && insideM2.empty())
		return false;

	//generate contacts
	generateContacts(r1, r2, insideM1, normal, penetration, u, c);
	generateContacts(r2, r1, insideM2, -normal, penetration, u, c);

	return true;
}
bool Collision::insideSphere(RigidBody* r, Hitbox& hitbox, glm::vec3 center, float radius, Contact* contact)
{
	//early cheack
	float hitboxRadius = hitbox.getRadious();
	float distance = glm::distance(hitbox.center, center);
	if (distance > hitboxRadius + radius)
		return false;

	//check distance from each side of hitbox
	glm::vec3 totalSide = glm::vec3(0);
	for (int i = 0; i < hitbox.vertices.size() / 3; i+=2)
	{
		glm::vec3 p = hitbox.worldSpace(hitbox.vertices[i * 3].pos);
		glm::vec3 normal = hitbox.getNormal(i * 3);

		float distance = Math::planeDistance(p, normal, center);
		if (distance > 0)
		{
			totalSide += normal * distance;
		}
	}

	
	//find point and poenetration
	float penetration = radius - glm::length(totalSide);
	glm::vec3 point = center - totalSide;

	//another check
	if (penetration < 0)
		return false;

	//at this point there is contact
	if(contact)
		*contact = Contact(r, nullptr, glm::normalize(totalSide), penetration, point, 0, 0);
	return true;
	
}
bool Collision::inside(RigidBody& r1, RigidBody& r2, float u)
{
	bool collide = false;
	for (Collider*& collider1 : r1.geometry)
	{
		for (Collider* collider2 : r2.geometry)
		{
			if (inside(&r1, collider1->hitbox, &r2, collider2->hitbox, true))
				collide = true;
		}
	}
	return collide;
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





std::vector<glm::vec3> Collision::pointsInsideBody(Mesh& body, Mesh& other)
{
	//get points in world space of other
	std::vector<glm::vec3> points;
	for (glm::vec3& point : other.points)
	{
		points.push_back(other.worldSpace(point));
	}

	//for each face
	for (int i = 0; i < body.vertices.size() / 3; i++)
	{
		glm::vec3 p = body.worldSpace(body.vertices[i * 3].pos);
		glm::vec3 normal = body.getNormal(i * 3);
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
std::vector<glm::vec3> Collision::pointsFromEdges(Mesh& body, Mesh& other)
{
	std::vector<glm::vec3> points;

	//for each face
	for (int i = 0; i < body.vertices.size() / 3; i++)
	{
		glm::vec3 t1 = body.worldSpace(body.vertices[i * 3].pos);
		glm::vec3 t2 = body.worldSpace(body.vertices[i * 3 + 1].pos);
		glm::vec3 t3 = body.worldSpace(body.vertices[i * 3 + 2].pos);

		//each triangle of r2
		for (int k = 0; k < other.vertices.size() / 3; k++)
		{
			glm::vec3 p1 = other.worldSpace(other.vertices[k*3].pos);
			glm::vec3 p2 = other.worldSpace(other.vertices[k*3 + 1].pos);
			glm::vec3 p3 = other.worldSpace(other.vertices[k*3 + 2].pos);
			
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





bool Collision::SAT(Mesh& body, Mesh& other, glm::vec3& finalNormal, float& finalPenetration)
{

	//find all axis
	std::vector<glm::vec3> axises = findNormals(body, other);
	
	//project on each axis and find smallest pentration
	float minDistance = 999;
	for (glm::vec3& axis : axises)
	{
		float bmax, bmin, omax, omin;
		projectAxis(body, axis, bmax, bmin);
		projectAxis(other, axis, omax, omin);

		float d1 = bmax - omin;
		float d2 = omax - bmin;

		//return if find one axis with seperation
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

void Collision::generateContacts(RigidBody* body, RigidBody* other, std::vector<glm::vec3>& pointsInside, glm::vec3 normal, float penetration, float u, float c)
{
	for (glm::vec3& point : pointsInside)
	{
		globalContacts.push_back(Contact(body, other, normal, penetration, point, u, c));
	}
}



std::vector<glm::vec3> Collision::findNormals(Mesh& mesh1, Mesh& mesh2)
{
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> normals1;
	std::vector<glm::vec3> normals2;
	for (int i = 0; i < mesh1.vertices.size() / 3; i++)
	{
		glm::vec3 bodyNormal = mesh1.getNormal(i * 3);
		bool exist = false;
		for (glm::vec3& normal : normals1)
		{
			if (normal * normal ==  bodyNormal * bodyNormal)
			{
				exist = true;
				break;
			}
		}
		if (!exist)
		{
		normals1.push_back(bodyNormal);
		}
	}

	for (int i = 0; i < mesh2.vertices.size() / 3; i++)
	{
		glm::vec3 bodyNormal = mesh2.getNormal(i * 3);
		bool exist = false;
		for (glm::vec3& normal : normals2)
		{
			if (normal * normal == bodyNormal * bodyNormal)
			{
				exist = true;
				break;
			}
		}
		if (!exist)
		{
			normals2.push_back(bodyNormal);
		}
	}

	
	//delete duplicates for both
	for (int i = 0; i < normals1.size(); i++)
	{
		for (int k = 0; k < normals2.size(); k++)
		{
			if (normals1[i] * normals1[i] == normals2[k] * normals2[k])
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
	//set seperate velocity
	for (Contact& contact : contacts)
	{
		contact.updateSeperateVelocity();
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

		float maxPenetration = 0.00;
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
		updatePenetrations(contact.body, contact.other, -otherPush, otherPush, contact.relBody, contact.relOther);
		
		iteration++;	
	}
	
	
}

void ContactGroup::updatePenetrations(RigidBody* r1, RigidBody* r2, glm::vec3 push1, glm::vec3 push2, glm::vec3 pop1, glm::vec3 pop2)
{
	int contactNum = 0;
	for (Contact& contact : contacts)
	{
		glm::vec3 otherMovement = glm::vec3(0);
		glm::vec3 bodyMovement = glm::vec3(0);

		//calculate pBody and pOther
		if (contact.body == r1)
		{
			bodyMovement = r1->pushImpact(push1, pop1, contact.relBody + r1->center);
		}
		if (contact.body == r2)
		{
			bodyMovement = r2->pushImpact(push2, pop2, contact.relBody + r2->center);
		}
		if (contact.other == r1)
		{
			otherMovement = r1->pushImpact(push1, pop1, contact.relOther + r1->center);
		}
		if (contact.other == r2)
		{
			otherMovement = r2->pushImpact(push2, pop2, contact.relOther + r2->center);
		}

		//update penetration
		contact.penetration += glm::dot(contact.normal, bodyMovement - otherMovement);
		

		contactNum++;
	}
}



glm::vec3 Contact::solvePenetration()
{
	if (c < 0)
		return glm::vec3(0);

	float unitPushImpact = glm::dot(normal, other->pushImpact(normal, relOther, relOther) + body->pushImpact(normal, relBody, relBody));
	float pushLength = penetration / unitPushImpact;
	glm::vec3 push = normal * pushLength;

	//apply changes
	other->applyPush(push, relOther + other->center);
	body->applyPush(-push, relBody + body->center);

	//return push for Other
	return push;
}

void Contact::solveVelocity()
{
	glm::vec3 relVelocity = other->getVelocity(relOther + other->center) - body->getVelocity(relBody + body->center);

	//contact space
	relVelocity = worldToContact * relVelocity;
	float deltaNormal = -std::min(accumulatedNormal, relVelocity.y - seperateVelocity);
	accumulatedNormal += deltaNormal;


	//calculate matrix from impulse to deltaRelVelocity in mesh local-space
	glm::mat3 impulseToVel;
	impulseToVel[0] = other->impulseImpact(glm::vec3(1, 0, 0), relOther) + body->impulseImpact(glm::vec3(1, 0, 0), relBody);
	impulseToVel[1] = other->impulseImpact(glm::vec3(0, 1, 0), relOther) + body->impulseImpact(glm::vec3(0, 1, 0), relBody);
	impulseToVel[2] = other->impulseImpact(glm::vec3(0, 0, 1), relOther) + body->impulseImpact(glm::vec3(0, 0, 1), relBody);

	//transform impulseToVel to contact-space
	impulseToVel = worldToContact * impulseToVel * contactToWorld;

	//inverse matrix
	glm::mat3 velToImpulse = glm::inverse(impulseToVel);

	
	//find impulse to reset velocity 
	glm::vec3 deltaVelocity(-relVelocity.x, deltaNormal, -relVelocity.z);		//contact space
	glm::vec3 impulse = velToImpulse * deltaVelocity;	//contact space

	//friction
	float tangentLength = std::sqrt(impulse.x * impulse.x + impulse.z * impulse.z);
	
	//dynamic friction
	if (tangentLength > std::abs(impulse.y) * u)
	{
		//normalize tangent components
		impulse.x /= tangentLength;
		impulse.z /= tangentLength;

		//find new impulse
		impulse.y = deltaNormal / (impulseToVel[1].y + impulseToVel[0].y * impulse.x * u + impulseToVel[2].y * impulse.z * u);
		impulse.x *= std::abs(impulse.y * u);
		impulse.z *= std::abs(impulse.y * u);
	} 
	//convert impulse back to world-space
	impulse = contactToWorld * impulse;

	//apply impulse
	other->applyImpulse(impulse, relOther + other->center);
	body->applyImpulse(-impulse, relBody + body->center);

}

float Contact::getClosingVelocity()
{
	glm::vec3 bodyVel = body->getVelocity(relBody + body->center);
	glm::vec3 otherVel = other->getVelocity(relOther + other->center);
	return glm::dot(normal, otherVel - bodyVel);
}

float Contact::getCorrection()
{
	float closingVelocity = getClosingVelocity();
	return -std::min(accumulatedNormal, closingVelocity - seperateVelocity);
}
void Contact::updateSeperateVelocity()
{
	seperateVelocity = -c * getClosingVelocity();
}
Contact::Contact(RigidBody* body, RigidBody* other, glm::vec3 normal, float penetration, glm::vec3 point, float u, float c)
{
	this->body = body;
	this->other = other;

	//handle empty rigidbodies
	if (this->body == nullptr)
		this->body = &emptyBody;
	if (this->other == nullptr)
		this->other = &emptyBody;

	this->normal = normal;
	this->penetration = penetration;
	relBody = point - this->body->center;
	relOther = point - this->other->center;
	seperateVelocity = 0;
	accumulatedNormal = 0;
	contactToWorld[1] = normal;
	contactToWorld[0] = glm::normalize(glm::cross(normal, glm::vec3(0.3333, -1.333, 3.5)));
	contactToWorld[2] = glm::normalize(glm::cross(normal, contactToWorld[0]));
	worldToContact = glm::inverse(contactToWorld);
	this->u = u;
	this->c = c;

	
}



