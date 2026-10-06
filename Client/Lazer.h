#pragma once
#include"Gun.h"
#include"Interpolator.h"


class Lazer : public Gun
{
public:
	Model lazer;
	int reloadTime;

	Lazer() = default;
	Lazer(Collider collider, Model gunModel, Model lazer, float turnAngle, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;

	void fire(Game& game) override;
	void drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
	void setLength(World& world);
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
	bool pressSpace;

	void lazerAnimation(float tickRatio);
	

	//sound
	Sound lazerSound;
};