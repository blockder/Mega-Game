#include"Sniper.h"
#include"Game.h"
#include"EngineMath.h"


Sniper::Sniper(Collider collider, Model gunModel, Model muzzleFlash, float turnAngle, int maxAmmo, int shootDelay, int reloadTime)
	:Gun(collider, gunModel, GunType::sniper, turnAngle)
{
	this->muzzleFlash = muzzleFlash;
	bigCrosshair = Square(glm::vec3(0), 1, 1 , "Textures/big_crosshair.png");
	this->maxAmmo = maxAmmo;
	ammo = maxAmmo;
	leftClickFire = false;
	leftClickMov = false;
	aimMode = false;
	crossAngle = glm::vec2(0);
	targetAngle = glm::vec2(0);
	angularSpeed = glm::vec2(0.5, 0.25);

	//timers
	reload = Timer(reloadTime);
	reload.time = 0;
	shootDelayTimer = Timer(shootDelay);
	flashScale = Interpolator(0, 1);
	ultimateIcon = Square(glm::vec3(0.5, -0.5, 0), 0.1, 0.1, "Textures/button.png");
	ultimateIcon.setColor(glm::vec3(5));
	ultimateBar = Bar(glm::vec2(0.5, -0.6),0.1, 0.01, glm::vec3(0.45, 0.55, 1.00));
	ultimateBar.setProgress(0);
	ultimateActive = false;
	bonusShootDelay = 0;

	//sound
	gunshot = Sound("Media/sniper_shot.wav", 1);
	gunshot.setVolume(0.05);
}
std::unique_ptr<Gun> Sniper::clone()
{
	return std::make_unique<Sniper>(*this);
}

void Sniper::setCrossHair(float aspectRatio)
{
	bigCrosshair.setScale(aspectRatio, 1);
	bigCrosshair.setUV(glm::vec2(aspectRatio, 1), glm::vec2(-aspectRatio/2 + 0.5, 0));

	glTextureParameteri(bigCrosshair.getTexture(), GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTextureParameteri(bigCrosshair.getTexture(), GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}
void Sniper::drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{
	//aim mode
	if (aimMode)
	{
		bigCrosshair.draw(render2d, camera.aspectRatio);
	}
	else
	{
		if (flashScale.t < 1)
		{
			muzzleFlash.draw(effect3d, camera);
		}
	}
	ultimateIcon.draw(render2d, camera.aspectRatio);
	ultimateBar.draw(render2d, camera.aspectRatio);

}

void Sniper::startAnimation()
{
	flashScale.t = 0;
	gunshot.setPos(model.center);
	gunshot.play();
}

void Sniper::Animation(Bar& ammoBar, float tickRatio)
{
	if (reload.time > 0)
	{
		ammoBar.addProgress(1.0 / reload.duration / tickRatio);
	}

	if (flashScale.t < 1)
	{
		muzzleFlash_animation(tickRatio);
	}

	
}

void Sniper::movement(Tank& tank, GLFWwindow* window, float time, Camera& camera)
{
	aimMode = false;
	tank.render = true;
	camera.setFOV(90);


	if (tank.health == 0)
		return;
	//rotate from keys
	Gun::movement(tank, window, time, camera);

	//camera movement
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	bool ableToShoot = shootDelayTimer.time == 0 && ammo > 0;
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		camera.active = false;

		//first time click
		if (!leftClickMov)
		{
			camPos = Interpolator(camera.location, collider.hitbox.center);
			camRot = Interpolator(camera.rotation, glm::mat3(model.rotation.getMatrix()));
		}
		leftClickMov = true;

		//zoom in
		if (camPos.t < 1)
		{
			if (ableToShoot)
			{
				std::vector<float> camEnd = Interpolator::makeArray(collider.hitbox.center);
				camEnd.insert(camEnd.begin(), 1);
				camPos.values[1] = camEnd;
				float step = 1 * time;
				camera.location = Interpolator::toVec(camPos.interpolate(step));
				camera.rotation = Interpolator::toMat3(camRot.interpolate(step));

			}
			else
				camera.active = true;
		}
		else
		{
			aimModeFunc(window, camera, tank, time);
		}
	}
	else 
	{
		//on exit
		if (leftClickMov)
		{
			leftClickMov = false;
			camera.active = true;
		}
		
	}


}
void Sniper::aimModeFunc(GLFWwindow* window, Camera& camera, Tank& tank, float time)
{
	aimMode = true;
	tank.render = false;
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

	//update camera
	camera.location = collider.hitbox.center;
	camera.rotation = model.rotation.getMatrix();
	camera.setFOV(45);

	//aim turret
	glm::vec2 mouse = Math::getMouse(window, camera.screenWidth, camera.screenHeight);

	//reset the cursor
	camera.resetMouse(window);

	//get angles
	targetAngle += mouse * 10.0f;

	//limit angle
	targetAngle.y = glm::clamp(targetAngle.y, -max_y_angle, max_y_angle);

	//calculate speed
	glm::vec2 speed = (targetAngle - crossAngle) * time * 4.0f;

	if (glm::length(speed) > 0.05)
	{
		glm::vec3 localUp(0, 1, 0);
		glm::vec3 side = rotation.rotate(glm::vec3(1, 0, 0));

		Quaternion rotX = Quaternion(localUp, -speed.x  * time);
		Quaternion rotY = Quaternion(side, speed.y * time);
	
		Quaternion nextRot = rotX * rotY * rotation;
		rotation = nextRot;
		rotation.normalize();
		crossAngle += speed;
	}
}
void Sniper::fire(Game& game)
{
	markPlayers(game.world, reload.time == 0 && shootDelayTimer.time == 0);

	//ultimate load
	if (ultimateBar.t < 1)
	{
		ultimateBar.addProgress(1.0 / 1200);
	}
	if (reload.step())
	{
		if (reload.time == 0)
		{
			ammo = maxAmmo;
			game.menu.ammoBar.setProgress(1);
		}
		return;
	}
	if (ultimateBar.t == 1 && !ultimateActive)
	{
		ultimateIcon.setColor(glm::vec3(1.0f));
		if (glfwGetKey(game.window, GLFW_KEY_R) == GLFW_PRESS)
		{
			ultimateIcon.setColor(glm::vec3(5));
			ultimateActive = true;
		}
	}
	
	if (shootDelayTimer.step())
	{
		return;
	}
	if (glfwGetMouseButton(game.window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		leftClickFire = true;
	if (!(leftClickFire && glfwGetMouseButton(game.window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) && glfwGetKey(game.window, GLFW_KEY_SPACE) == GLFW_RELEASE)
		return;


	//fire
	ammo--;
	if (ammo == 0)
		reload.reset();
	else 
		shootDelayTimer.reset();
	game.menu.ammoBar.setProgress((float)ammo / maxAmmo);
	leftClickFire = false;
	startAnimation();
	float Damage = damage;
	if (ultimateActive)
	{
		Damage *= -1;
		ultimateActive = false;
		ultimateBar.setProgress(0);
	}

	sendBullet(*game.client, game.world.myId, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), Damage);
	

}
void Sniper::markPlayers(World& world, bool readyToFire)
{
	Packet::Team myTeam = world.getPlayer(world.myId).team;
	glm::vec3 ray = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 loc = collider.hitbox.center;
	for (Tank& player : world.players)
	{
		if (player.id == world.myId)
			continue;
		glm::vec3 hit;
		if (player.team != myTeam && (ultimateActive || readyToFire && player.damageHitbox.touchRay(loc, ray, hit)))
		{
			player.glow = true;
		}
		else
			player.glow = false;

	}
}
void Sniper::muzzleFlash_animation(float tickRatio)
{
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	muzzleFlash.center = model.center + front * 3.0f + up * 0.3f;
	muzzleFlash.rotation = model.rotation * Quaternion(0, -1, 0, 0);

	float step = 1.0 / 2 / tickRatio;
	muzzleFlash.scale = flashScale.interpolate(step)[0] * glm::vec3(1.5, 1.5, 0.5) * 2.0f;
}
void Sniper::reset(Bar& ammoBar)
{
	reload.time = 0;
	ammo = maxAmmo;
	ammoBar.setProgress(1);
	leftClickFire = false;
	flashScale.t = 1;
	/*shootDelay -= bonusShootDelay;
	bonusShootDelay = 0;
	shootDelayTimer.duration = shootDelay;*/
	shootDelayTimer.time = 0;
}



Button Sniper::getUpgradeButton(Item* item)
{
	return Button(Square(glm::vec3(0), 0.1, 0.1, "Textures/button.png"), [this, item]() {
		bonusShootDelay += -2;
		shootDelay += -2;
		shootDelayTimer.duration = shootDelay;
		});
}

Item Sniper::getUpgradeItem()
{
	return Item( 2, 4);
}