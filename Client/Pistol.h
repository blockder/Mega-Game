#pragma 
#include"Gun.h"
#include"Timer.h"



class Pistol : public Gun
{
public:
	int maxAmmo;
	int ammo;
	int shootDelay;
	int reloadTime;

	Pistol(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;
	void draw(Shader& shaderProgram, Shader& effect, Camera& camera) override;
	void startAnimation() override;
	void reloadAnimation(Bar& ammoBar, float tickRatio) override;

	void fire(Tank& tank, Network::Client& client, GLFWwindow* window) override;

private:
	Timer reload;
	Timer shootInterval;
	Timer flashTimer;
	Model muzzleFlash;
	void muzzleFlash_animation(Shader& shaderProgram, Camera& camera);
	
};