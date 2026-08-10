#pragma 
#include"Gun.h"
#include"Timer.h"
#include"Interpolator.h"



class Pistol : public Gun
{
public:
	int maxAmmo;
	int ammo;
	int shootDelay;
	int reloadTime;

	Pistol(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;
	void draw(Shader& render3d, Shader& effect3d, Shader& render2d, Camera& camera) override;
	void startAnimation() override;
	void Animation(Bar& ammoBar, float tickRatio) override;

	void fire(Tank& tank, Network::Client& client, GLFWwindow* window) override;

private:
	Timer reload;
	Timer shootInterval;
	Interpolator flashScale;
	Model muzzleFlash;
	void muzzleFlash_animation(float tickRatio);
	
};