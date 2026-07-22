#pragma once
#include<cmath>
#include"Quaternion.h"
#include<glm/glm.hpp>


namespace Packet
{
	struct BodyState
	{
		glm::vec3 position;
		Quaternion rotation;
		glm::vec3 velocity;
		glm::vec3 angularVelocity;
		BodyState() = default;
		BodyState(glm::vec3 position, Quaternion rotation, glm::vec3 velocity, glm::vec3 angularVelocity)
			: position(position), rotation(rotation), velocity(velocity), angularVelocity(angularVelocity) {}
	};
	struct Hitbox
	{
		glm::vec3 position;
		Quaternion rotation;
		float width;
		float height;
		float depth;
		Hitbox() = default;
		Hitbox(glm::vec3 position, Quaternion rotation, float width, float height, float depth)
			: position(position), rotation(rotation), width(width), height(height), depth(depth) { }
	};
	struct Model
	{
		glm::vec3 center;
		Quaternion rotation;
		Model() = default;
		Model(glm::vec3 center, Quaternion rotation)
			: center(center), rotation(rotation) {}
	};
	struct Bullet
	{
		int playerId;
		glm::vec3 loc;
		glm::vec3 direction;
		float damage;
		Bullet() = default;
		Bullet(int playerId, glm::vec3 loc, glm::vec3 direction, float damage)
			: playerId(playerId), loc(loc), direction(direction), damage(damage) {}
	};
	enum class Team
	{
		red,
		blue,
	};
	struct Flag
	{
		Team team;
		glm::vec3 pos;
		int teamScore;
		int holder;
		bool stolen;
		Flag() = default;
		Flag(Team team, glm::vec3 pos, int teamScore, int holder, bool stolen)
			:team(team), pos (pos), teamScore(teamScore), holder(holder), stolen(stolen) {}
	};
	
}