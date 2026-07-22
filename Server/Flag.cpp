#include"Flag.h"

Flag::Flag(Mesh hitbox, glm::vec3 base, Packet::Team team)
{
	this->hitbox = hitbox;
	this->base = base;
	this->team = team;
	teamScore = 0;
	holder = -1;
	stolen = false;
}

void Flag::sendFlag(Network::Server& server)
{
	Packet::Flag flag(team, hitbox.center, teamScore, holder, stolen);

	Message output("flag");
	output.addSimple(flag);
	server.addEvent(output, -1, Network::ALL, false);
}
