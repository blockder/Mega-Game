#include"Pistol.h"
#include"Tank.h"

Pistol::Pistol(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime) 
	: Gun(collider, gunModel, GunType::pistol, turnAngle)
{
	this->muzzleFlash = muzzleFlash;
	this->maxAmmo = maxAmmo;
	ammo = maxAmmo;
	this->shootDelay = shootDelay;
	this->reloadTime = reloadTime;

	reload = Timer(reloadTime);
	shootInterval = Timer(shootDelay);
	flashTimer = Timer(5);
	flashTimer.time = 0;
	
}

std::unique_ptr<Gun> Pistol::clone()
{
	return std::make_unique<Pistol>(*this);
}

void Pistol::draw(Shader& shaderProgram, Shader& effect, Camera& camera)
{
	Gun::draw(shaderProgram, effect, camera);

	//draw muzzle flash
	if (flashTimer.step())
	{
		muzzleFlash_animation(effect, camera);
	}
	
}

void Pistol::fire(Tank& tank, Network::Client& client,  GLFWwindow* window)
{
	if (ammo == 0)
	{
		shootInterval.time = 0;
		if (reload.step())
		{
			return;
		}
		ammo = maxAmmo;
		reload.reset();
		tank.ammoBar.setProgress(1);
	}
	if (shootInterval.step())
		return;
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
		return;

	//shot
	shootInterval.reset();
	ammo--;
	tank.ammoBar.setProgress((float)ammo / maxAmmo);
	startAnimation();

	//send message
	Packet::Bullet bullet(tank.id, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), 2);
	Message fire("bullet");
	fire.addSimple(bullet);
	client.addEvent(fire, false);

}

void Pistol::startAnimation()
{
	flashTimer.reset();
}
void Pistol::reloadAnimation(Bar& ammoBar, float tickRatio)
{
	if (ammo == 0)
	{
		ammoBar.addProgress(1.0 / reload.duration / tickRatio);
	}
}
void Pistol::muzzleFlash_animation(Shader& shaderProgram, Camera& camera)
{
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	muzzleFlash.center = model.center + front * 2.7f + up * 0.3f;
	muzzleFlash.rotation = model.rotation * Quaternion(0, -1, 0, 0);
	muzzleFlash.scale = (1 - (float)flashTimer.time/flashTimer.duration) * glm::vec3(1.5, 1.5, 0.5) * 2.0f;
	glDepthMask(GL_FALSE);
	muzzleFlash.draw(shaderProgram, camera);
	glDepthMask(GL_TRUE);

}

