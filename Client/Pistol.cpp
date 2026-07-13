#include"Pistol.h"

Pistol::Pistol(Model gunModel, float turnAngle, int maxAmmo, int shootDelay) : Gun(gunModel, GunType::pistol, turnAngle)
{
	this->maxAmmo = maxAmmo;
	ammo = maxAmmo;
	this->shootDelay = shootDelay;
}

std::unique_ptr<Gun> Pistol::clone()
{
	return std::make_unique<Pistol>(*this);
}

void Pistol::fire(GLFWwindow* window)
{

}