#include"DeathAnimation.h"
#include"Camera.h"
#include"Tank.h"
#include"UI.h"

DeathAnimation::DeathAnimation(Tank* tank, int fadeTimer, int flyTimer, int stayTimer, int invulTimer, glm::vec3 color, glm::vec3 respawnPoint)
{
	this->tank = tank;
	this->respawnPoint = respawnPoint;
	initiateDeath = true;
	deathFade = Timer(fadeTimer);
	camFly = Timer(flyTimer);
	camStay = Timer(stayTimer);
	invulDuration = Timer(invulTimer);

	deathColor = Interpolator(color, glm::vec3(0));
	explosionSound = Sound("Media/explosion.wav");
}

void DeathAnimation::startDeath(UI& menu, bool mainPlayer)
{
	if (initiateDeath && tank->health == 0)
	{
		//camera fly
		camPos = Interpolator(tank->physics.center, glm::vec3(0, 80, 0));
		Quaternion finalRot = Quaternion(glm::vec3(-1, 0, 0), glm::vec3(0, -1, 0)) * Quaternion(glm::vec3(0, 0, -1), glm::vec3(-1, 0, 0));
		camRot = Interpolator(tank->physics.rotation, finalRot);

		initiateDeath = false;

		if (mainPlayer)
		{
			//tank->base.maxHealth -= tank->base.bonusMaxHealth;
			//tank->base.bonusMaxHealth = 0;

			//reset gun
			tank->gun->reset(menu.ammoBar);

			//reset shop
			menu.shop.reset();

			//play death sound
			explosionSound.setPos(tank->physics.center);
			explosionSound.play();
		}
	
	}
}

void DeathAnimation::deathProgression(Network::Client& client, UI& menu, bool mainPlayer)
{
	startDeath(menu, mainPlayer);

	//death fase
	if (deathFade.step())
		return;

	//camFly
	if (camFly.step())
		return;

	//camStay
	if (camStay.step())
		return;

	//invulnerable duration
	if (invulDuration.step())
		return;

	//respawn
	if (mainPlayer)
	{
		respawn();
		Message output("player");
		output.addSimple(tank->id);
		output.add("health");
		output.addSimple(tank->health);
		client.addUpdate(output);
	}
}

void DeathAnimation::respawn()
{
	tank->base.model.setOpacity(1);
	tank->gun->model.setOpacity(1);
	deathColor.t = 0;
	tank->health = tank->base.maxHealth;
	initiateDeath = true;
	

	//reset timers
	camFly.reset();
	camStay.reset();
	deathFade.reset();
	invulDuration.reset();
}

void DeathAnimation::respawnAnimation(Camera& camera, float tickRatio)
{
	//death animation
	if (deathFade.time > 0)
	{
		tank->base.locked = true;
		camera.active = false;
		return;
	}

	//top view
	if (camFly.time > 0)
	{
		glm::vec3 newCamPos = Interpolator::toVec(camPos.interpolate(1.0 / camFly.duration / tickRatio));
		Quaternion newCamRot = Interpolator::toQuat(camRot.interpolate(1.0 / camFly.duration / tickRatio));
		camera.location = newCamPos;
		camera.rotation = glm::mat3(newCamRot.getMatrix());
		return;
	}

	//cam stay
	if (camStay.time > 0)
		return;

	//invulnerable duration
	if (invulDuration.time > 0)
	{
		if (tank->base.locked)
		{
			tank->physics.velocity = glm::vec3(0);
			tank->physics.angularVelocity = glm::vec3(0);
			tank->setCenter(respawnPoint);
			tank->setRotation(Quaternion());
			tank->gun->rotation = tank->physics.rotation;
		}
		tank->base.locked = false;
		camera.active = true;
		return;
	}
}

void DeathAnimation::deathAnimation(float tickRatio)
{
	//death animation
	if (deathFade.time > 0)
	{
		glm::vec3 color = Interpolator::toVec(deathColor.interpolate(1.0 / deathFade.duration / tickRatio));
		tank->base.model.setColor(color);
		tank->gun->model.setColor(color);
		tank->base.model.setOpacity(1 - deathColor.t);
		tank->gun->model.setOpacity(1 - deathColor.t);
		return;
	}

	//wait for camfly
	if (camFly.time > 0 || camStay.time > 0)
		return;

	//invulnerable duration
	if (invulDuration.time > 0)
	{
		glm::vec3 color = Interpolator::toVec(deathColor.lerp(0));
		tank->base.model.setColor(color);
		tank->gun->model.setColor(color);
		tank->base.model.setOpacity(0.5);
		tank->gun->model.setOpacity(0.5);
		return;
	}

}