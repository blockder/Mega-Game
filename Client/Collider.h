#pragma once
#include"Packets.h"
#include"Hitbox.h"

struct Collider
{
	Hitbox hitbox;
	Transform transform;

	Collider() = default;
	Collider(Hitbox hitbox, Transform transform)
		:hitbox(hitbox), transform(transform) {}
};