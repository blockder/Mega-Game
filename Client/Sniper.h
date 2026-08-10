#pragma once
#include"Gun.h"
#include"Timer.h"
#include"Interpolator.h"
#include"Square.h"
#include"Bar.h"

class Sniper : public Gun
{
	friend class Tank;
public:
	Model muzzleFlash;
	Square bigCrosshair;
	int maxAmmo;
	int ammo;

	Sniper() = default;
	Sniper(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;

	void draw(Shader& render3d, Shader& effect, Shader& render2d, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;
	void movement(Tank& tank, GLFWwindow* window, float time, Camera& camera) override;
	void fire(Tank& tank, Network::Client& client, GLFWwindow* window) override;
private:
	Timer reload;
	Timer shootDelay;

	//movement
	bool leftClickMov;
	Interpolator camPos;
	Interpolator camRot;
	glm::vec2 crossAngle;
	glm::vec2 targetAngle;
	glm::vec2 angularSpeed;
	bool aimMode;
	void aimModeFunc(GLFWwindow* window, Camera& camera, Tank& tank, float time);

	//fire
	Bar ultimateBar;
	Square ultimateIcon;
	bool ultimateActive;
	bool leftClickFire;

	//animation
	Interpolator flashScale;
	void muzzleFlash_animation(float tickRatio);
};