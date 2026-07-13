#pragma 
#include"Gun.h"

class Pistol : public Gun
{
public:
	int maxAmmo;
	int ammo;
	int shootDelay;

	Pistol(Model gunModel, float turnAngle, int maxAmmo, int shootDelay);
	std::unique_ptr<Gun> clone() override;

	void fire(GLFWwindow* window) override;
	
};