#pragma once
#include"Gun.h"
#include"Interpolator.h"

class World;
class Lazer : public Gun
{
public:
	Model lazer;
	int reloadTime;
	World* world;

	Lazer() = default;
	Lazer(Collider collider, Model gunModel, Model lazer, World* world, float turnAngle, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;

	void fire(Tank& tank, Network::Client& client, GLFWwindow* window) override;
	void draw(Shader& render3d, Shader& effect3d, Shader& render2d, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
private:
	Timer reload;
	Timer shootDelay;
	Interpolator changeColor;
	Interpolator fade;
	int animationPhase;
	bool pressSpace;

	void lazerAnimation(float tickRatio);
	void setLength();
};