#pragma once
#include"Gun.h"
#include"Interpolator.h"


class Lazer : public Gun
{
public:
	Model lazer;
	int reloadTime;
	World* world;

	Lazer() = default;
	Lazer(Collider collider, Model gunModel, Model lazer, World* world, float turnAngle, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;

	void fire(Game& game) override;
	void draw(Shader& render3d, Shader& effect3d, Shader& render2d, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
	void reset(Bar& ammoBar) override;
	Item getUpgradeItem() override;
	Button getUpgradeButton(Item* item) override;
private:
	float damage = 20;
	int reloadTimeBonus;
	Timer reload;
	Timer shootDelay;
	Interpolator changeColor;
	Interpolator fade;
	int animationPhase;
	bool pressSpace;

	void lazerAnimation(float tickRatio);
	void setLength();
};