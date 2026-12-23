#include"Pistol.h"
#include"Game.h"

Pistol::Pistol(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime) 
	: Gun(collider, gunModel, GunType::pistol, turnAngle)
{
	this->muzzleFlash = muzzleFlash;
	this->maxAmmo = maxAmmo;
	ammo = maxAmmo;
	this->shootDelay = shootDelay;
	this->reloadTime = reloadTime;
	bonusDamage = 0;

	reload = Timer(reloadTime);
	shootInterval = Timer(shootDelay);
	flashScale = Interpolator(0, 1);
	flashScale.t = 1;
	
	//sound
	gunshot = Sound("Media/pistol_shot.wav", 1);
	gunshot.setVolume(0.005);
}

std::unique_ptr<Gun> Pistol::clone()
{
	return std::make_unique<Pistol>(*this);
}

void Pistol::drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{
	//draw muzzle flash
	if (flashScale.t < 1)
	{
		muzzleFlash.draw(effect3d, camera);
	}
	
}

void Pistol::fire(Game& game)
{
	markPlayers(game.world, ammo > 0 && shootInterval.time == 0);
	if (ammo == 0)
	{
		shootInterval.time = 0;
		if (reload.step())
		{
			return;
		}
		ammo = maxAmmo;
		reload.reset();
		game.menu.ammoBar.setProgress(1);
	}
	if (game.menu.chat.writeMode)
		return;
	if (shootInterval.step())
		return;
	if (glfwGetKey(game.window, GLFW_KEY_SPACE) == GLFW_RELEASE)
		return;

	//shot
	shootInterval.reset();
	ammo--;
	game.menu.ammoBar.setProgress((float)ammo / maxAmmo);
	startAnimation();
	sendBullet(*game.client, game.world.myId, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), damage);

}

void Pistol::startAnimation()
{
	flashScale.t = 0;
	gunshot.setPos(model.center);
	gunshot.play();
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
	muzzleFlash.center = model.center + front * 1.3f + up * 0.2f;
	muzzleFlash.rotation = model.rotation * Quaternion(0, -1, 0, 0);

	float step = 1.0 / 2 / tickRatio;
	muzzleFlash.scale = flashScale.interpolate(step)[0] * glm::vec3(1.5, 1.5, 0.5) * 1.0f;
}
void Pistol::reset(Bar& ammoBar)
{
	reload.reset();
	ammo = maxAmmo;
	ammoBar.setProgress(1);
	shootInterval.time = 0;
	flashScale.t = 1;
	//damage -= bonusDamage;
	//bonusDamage = 0;
}

Button Pistol::getUpgradeButton(Item* item)
{
	return Button(Square(glm::vec3(0), 0.1, 0.1, "Textures/button.png"), [this, item]() {
		bonusDamage += 1;
		damage += 1;
		});
}



Item Pistol::getUpgradeItem()
{
	return Item( 5, 5, 1);
}
