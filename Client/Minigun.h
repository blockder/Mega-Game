#pragma once
#include"Gun.h"

class Minigun : public Gun
{
public:
	int ammo;
	int maxAmmo;

	Minigun() = default;
	Minigun(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int startFire, int reloadTime);

	//virtual functions
	std::unique_ptr<Gun> clone() override;
	void drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
	void fire(Game& game) override;
	void reset(Bar& ammoBar) override;
	Item getUpgradeItem() override;
	Button getUpgradeButton(Item* item) override;
private:

	//timers
	Timer reload;
	Timer shootInterval;
	Timer startFire;
	Interpolator flashScale;

	//animation
	Model muzzleFlash;
	void muzzleFlash_animation(float tickRatio);

	//fire
	bool spacePress;
	float damage = 1;
	//sound
	Sound gunshot;
	
	
};