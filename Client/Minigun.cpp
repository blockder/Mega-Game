#include"Minigun.h"
#include"Game.h"

Minigun::Minigun(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int startFire, int reloadTime)
	: Gun(collider, gunModel, GunType::Minigun, turnAngle)
{
	//timers
	reload = Timer(reloadTime);
	shootInterval = Timer(2);
	this->startFire = Timer(startFire);
	flashScale = Interpolator(0, 1);
	this->muzzleFlash = muzzleFlash;

	//ammo
	ammo = maxAmmo;
	this->maxAmmo = maxAmmo;

	//fire
	spacePress = false;

	//sound
	gunshot = Sound("Media/minigun_shot.wav", 1);
	gunshot.setVolume(0.01);
	
}
std::unique_ptr<Gun> Minigun::clone()
{
	return std::make_unique<Minigun>(*this);
}

void Minigun::drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{
	//draw muzzle flash
	if (flashScale.t < 1)
	{
		muzzleFlash.draw(effect3d, camera);
	}
}

void Minigun::startAnimation()
{
	flashScale.t = 0;
	gunshot.setPos(model.center);
	gunshot.play();
}

void Minigun::Animation(Bar& ammoBar, float tickRatio)
{
	if (reload.time > 0)
	{
		ammoBar.addProgress(1.0 / reload.duration / tickRatio);
	}
	else if (startFire.time > 0)
	{
		ammoBar.addProgress(1.0 / startFire.duration / tickRatio / maxAmmo * ammo);
	}

	if (flashScale.t < 1)
	{
		muzzleFlash_animation(tickRatio);
	}
}

void Minigun::fire(Game& game)
{
	if (reload.step())
	{
		return;
	}
	if (ammo == 0)
	{
		ammo = maxAmmo;
		game.menu.ammoBar.setProgress(0);
	}
	if (game.menu.chat.writeMode)
		return;

	//check if space is held
	if (glfwGetKey(game.window, GLFW_KEY_SPACE) == GLFW_RELEASE)
	{
		spacePress = false;
		game.menu.ammoBar.setProgress(0);
		startFire.time = 0;
		return;
	}
	else if (!spacePress)
	{
		spacePress = true;
		startFire.reset();
	}
	if (startFire.step())
	{
		if(startFire.time == 0)
			game.menu.ammoBar.setProgress(float(ammo) / maxAmmo);
		return;
	}
	if (shootInterval.step())
	{
		return;
	}

	//fire
	ammo--;
	if (ammo == 0)
	{
		reload.reset();
	}
	else shootInterval.reset();
	game.menu.ammoBar.setProgress(float(ammo) / maxAmmo);
	startAnimation();
	sendBullet(*game.client, game.world.myId, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), damage);
		
	
}
void Minigun::reset(Bar& ammoBar)
{
	ammo = maxAmmo;
	ammoBar.setProgress(0);
	reload.time = 0;
	spacePress = false;
	shootInterval.time = 0;
	flashScale.t = 1;
	startFire.time = 0;
	


}
void Minigun::muzzleFlash_animation(float tickRatio)
{
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	float rotation = (std::rand() % 101 - 50) / 100.0;
	Quaternion muzzleRot(0, -1, -rotation, 0);
	muzzleFlash.center = model.center + front * 3.2f + up * 0.15f;
	muzzleFlash.rotation = model.rotation * muzzleRot;
	

	float step = 1.0 / 2 / tickRatio;
	muzzleFlash.scale = flashScale.interpolate(step)[0] * glm::vec3(1.0, 1.0, 0.5) * 3.0f;
}

Item Minigun::getUpgradeItem()
{
	return Item( 5 ,5, 1);
}
Button Minigun::getUpgradeButton(Item* item)
{
	return Button(Square(glm::vec3(0), 0.1, 0.1, "Textures/button.png"),
		[this, item]()
		{
			maxAmmo += 5;
			
		});
}
