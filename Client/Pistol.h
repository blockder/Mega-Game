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

	Pistol(Model gunModel, float turnAngle, int maxAmmo, int shootDelay, int reloadTime);
	std::unique_ptr<Gun> clone() override;

	void fire(Tank& tank, Network::Client& client, GLFWwindow* window) override;

private:
	Timer reload;
	Timer shootInterval;
	
};