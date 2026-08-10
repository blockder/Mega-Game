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
	flashScale = Interpolator(0, 1);
	flashScale.t = 1;
	
}

std::unique_ptr<Gun> Pistol::clone()
{
	return std::make_unique<Pistol>(*this);
}

void Pistol::draw(Shader& render3d, Shader& effect3d, Shader& render2d, Camera& camera)
{
	Gun::draw(render3d, effect3d, render2d, camera);

	//draw muzzle flash
	if (flashScale.t < 1)
	{
		glDepthMask(GL_FALSE);
		muzzleFlash.draw(effect3d, camera);
		glDepthMask(GL_TRUE);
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
	sendBullet(client, tank.id, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), 2);

}

void Pistol::startAnimation()
{
	flashScale.t = 0;
}
void Pistol::Animation(Bar& ammoBar, float tickRatio)
{
	if (ammo == 0)
	{
		ammoBar.addProgress(1.0 / reload.duration / tickRatio);
	}

	if (flashScale.t < 1)
	{
		muzzleFlash_animation(tickRatio);
	}
}
void Pistol::muzzleFlash_animation(float tickRatio)
{
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	muzzleFlash.center = model.center + front * 2.7f + up * 0.3f;
	muzzleFlash.rotation = model.rotation * Quaternion(0, -1, 0, 0);

	float step = 1.0 / 2 / tickRatio;
	muzzleFlash.scale = flashScale.interpolate(step)[0] * glm::vec3(1.5, 1.5, 0.5) * 2.0f;
}

