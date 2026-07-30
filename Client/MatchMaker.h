#pragma once
#include"Page.h"
#include"PlayerButton.h"
#include"Packets.h"
#include"Client.h"


class MatchMaker : public Page
{
public:
	MatchMaker(Lobby* lobby, int screenWidth, int screenHeight);

	void update(GLFWwindow* window, float time) override;

	void draw(Shader& render3d, Shader& render2d) override;
private:
	int myId;
	std::vector<PlayerButton> playerPool;
	std::vector<Square> blueTeam;
	std::vector<Square> redTeam;

	void createButtons();
	void listen();
	void handleEvent(Message event);
	void addPlayerPool(int playerId);
	void addTeam(int playerId, Packet::Team team);
	
};
