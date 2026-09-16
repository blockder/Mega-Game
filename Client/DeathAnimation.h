#pragma once
#include"Timer.h"
#include"Interpolator.h"
#include"Client.h"
#include"Sound.h"

class Tank;
class Camera;
class UI;
class DeathAnimation
{
public:

	Tank* tank;
	bool initiateDeath;
	Timer deathFade;
	Timer camFly;
	Timer camStay;
	Timer invulDuration;
	Interpolator deathColor;
	Interpolator camPos;
	Interpolator camRot;
	Sound explosionSound;

	DeathAnimation() = default;
	DeathAnimation(Tank* tank, int fadeTimer, int flyTimer, int stayTimer, int invulTimer, glm::vec3 color, glm::vec3 respawnPoint);
	void deathProgression(Network::Client& client, UI& menu, bool mainPlayer);
	void deathAnimation(float tickRatio);
	void respawnAnimation(Camera& camera, float tickRatio);
	void respawn();
private:
	void startDeath(UI& menu, bool mainPlayer);
	glm::vec3 respawnPoint;

};