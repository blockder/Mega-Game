#include"Pistol.h"
#include"Tank.h"

Pistol::Pistol(Model gunModel, float turnAngle, int maxAmmo, int shootDelay, int reloadTime) : Gun(gunModel, GunType::pistol, turnAngle)
{
	this->maxAmmo = maxAmmo;
	ammo = maxAmmo;
	this->shootDelay = shootDelay;
	this->reloadTime = reloadTime;

	reload = Timer(reloadTime);
	shootInterval = Timer(shootDelay);
}

std::unique_ptr<Gun> Pistol::clone()
{
	return std::make_unique<Pistol>(*this);
}

void Pistol::fire(Tank& tank, Network::Client& client,  GLFWwindow* window)
{
	if (ammo == 0)
	{
		tank.ammoBar.speed = 1.0 / reloadTime;
		if (reload.step())
		{
			tank.ammoBar.progress();
			return;
		}
		ammo = maxAmmo;
		reload.reset();
	}
	tank.ammoBar.speed = 0;
	if (shootInterval.step())
		return;
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
		return;

	//shot
	shootInterval.reset();
	ammo--;
	tank.ammoBar.setProgress((float)ammo / maxAmmo);

	//send message
	Packet::Bullet bullet(tank.id, tank.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), 2);
	Message fire("bullet");
	fire.addSimple(bullet);
	client.addEvent(fire, false);

}

