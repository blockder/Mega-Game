#pragma once
#include"Gun.h"
#include"Timer.h"
#include"Interpolator.h"
#include"Square.h"
#include"Bar.h"
#include"Sound.h"

class Sniper : public Gun
{
	friend class Tank;
public:
	Model muzzleFlash;
	int maxAmmo;
	int ammo;
	bool ultimateActive;
	bool aimMode;

	Sniper() = default;
	Sniper(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;

	void drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
	void movement(Tank& tank, GLFWwindow* window, float time, Camera& camera) override;
	void fire(Game& game) override;
	void reset(Bar& ammoBar) override;
	Button getUpgradeButton(Item* item) override;
	Item getUpgradeItem() override;
private:
	Timer reload;
	Timer shootDelayTimer;

	//movement
	bool leftClickMov;
	Interpolator camPos;
	Interpolator camRot;
	glm::vec2 crossAngle;
	glm::vec2 targetAngle;
	glm::vec2 angularSpeed;
	float max_y_angle = 30.0f;
	void aimModeFunc(GLFWwindow* window, Camera& camera, Tank& tank, float time);

	//fire
	float damage = 10;
	int shootDelay;
	int bonusShootDelay;
	bool leftClickFire;
	void markPlayers(World& world, bool readyToFire) override;

	//animation
	Interpolator flashScale;
	void muzzleFlash_animation(float tickRatio);

	//sound
	Sound gunshot;
};