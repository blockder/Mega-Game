#pragma once
#include"Timer.h"
#include"Interpolator.h"
#include"Client.h"
class Tank;
class Camera;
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

	DeathAnimation() = default;
	DeathAnimation(Tank* tank, int fadeTimer, int flyTimer, int stayTimer, int invulTimer, glm::vec3 color);
	void deathProgression();
	void deathAnimation(float tickRatio);
	void respawn(Network::Client& client, Camera& camera, float tickRatio, glm::vec3 respawnPoint);
	void respawn();
private:
	void startDeath();

};