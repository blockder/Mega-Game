#pragma once
#include"Gun.h"
#include"Partical System.h"
#include"Hitbox.h"

class FlameGun : public Gun
{
public:

	FlameGun() = default;
	FlameGun(Collider collider, Model gunModel, float turnAngle, int maxAmmo, int reloadTime);

	//virtual functions
	std::unique_ptr<Gun> clone() override;
	void draw(Shader& render3d, Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera) override;
	void updateCenter(Tank& tank) override;
	void updateRotation(Tank& tank) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
	void fire(Game& game) override;
	void reset(Bar& ammoBar) override;
	Item getUpgradeItem() override;
	Button getUpgradeButton(Item* item) override;
private:
	Timer reload;
	Timer ammo;
	bool firing;

	//fire
	Hitbox damageHitbox;
	void damagePlayers(Game& game);

	//animation
	bool animationOn;
	ParticalSystem::Emission flame;
	ParticalSystem::Emission smoke;
	float initialSpeed = 10;
	void createEmission();
};