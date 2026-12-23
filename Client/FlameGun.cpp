#include"FlameGun.h"
#include"bar.h"
#include"Game.h"
#include<chrono>

FlameGun::FlameGun(Collider collider, Model gunModel, float turnAngle, int maxAmmo, int reloadTime)
	: Gun(collider, gunModel, GunType::flame, turnAngle)
{
	//timers
	this->reload = Timer(reloadTime);
	this->ammo = Timer(maxAmmo);

	//fire
	damageHitbox = Hitbox(glm::vec3(0), collider.hitbox.width, collider.hitbox.width , 5, "Textures/blank.png");
	damageHitbox.opacity = 0.3;
	createEmission();

	//reset
	animationOn = false;
	firing = false;
	reload.time = 0;

	//sound
	fireSound = Sound("Media/fire_shot.wav", 1);
	fireSound.setVolume(0.1);
	
}

std::unique_ptr<Gun> FlameGun::clone()
{
	return std::make_unique<FlameGun>(*this);
}

void FlameGun::drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{	
	smoke.draw(partical, camera);
	flame.draw(partical, camera);
	
}




void FlameGun::updateCenter(Tank& tank)
{
	Gun::updateCenter(tank);

	//update damage hitbox
	glm::vec3 localForward = model.rotation.rotate(glm::vec3(0, 0, -1));
	float forward = damageHitbox.scale.z + collider.hitbox.scale.z + 4.0f;
	damageHitbox.center = collider.hitbox.center + localForward * forward;

	//update emission
	flame.loc = collider.hitbox.center + localForward * 5.6f;
	smoke.loc = collider.hitbox.center + localForward * 5.6f;
	fireSound.setPos(flame.loc);
}

void FlameGun::updateRotation(Tank& tank)
{
	Gun::updateRotation(tank);

	//update damage hitbox
	damageHitbox.rotation = model.rotation;

	//update emission
	flame.setDirection(model.rotation); 
	smoke.setDirection(model.rotation);
}

void FlameGun::startAnimation()
{
	animationOn = !animationOn;
}

void FlameGun::Animation(Bar& ammoBar, float tickRatio)
{
	//reload animation
	if (reload.time > 0)
	{
		ammoBar.addProgress(1.0 / tickRatio / reload.duration);
	}

	if (firing )
	{
		ammoBar.addProgress(-1.0 / tickRatio / ammo.duration);

	}

	//flame animation
	flame.integrate(1.0 / 20 / tickRatio);
	smoke.integrate(1.0 / 20 / tickRatio);
	if (animationOn)
	{
		smoke.spawn();
		flame.spawn();

		//play sound
		if(!fireSound.isPlaying())
		fireSound.play();
	}
	else
		fireSound.stop();
	

}

void FlameGun::fire(Game& game)
{
	if (reload.step())
	{
		return;
	}

	if (glfwGetKey(game.window, GLFW_KEY_SPACE) == GLFW_RELEASE)
	{
		animationOn = false;
		firing = false;
		sendFire(game, std::vector<int>());
		return;
	}
	if (game.menu.chat.writeMode)
		return;

	//fire
	animationOn = true;
	firing = true;
	ammo.step();
	if (ammo.time == 0)
	{
		animationOn = false;
		firing = false;
		reload.reset();
		ammo.reset();
	}
	damagePlayers(game);

}

void FlameGun::reset(Bar& ammoBar)
{
	ammoBar.setProgress(1);
	reload.time = 0;
	ammo.reset();
	firing = false;
	animationOn = false;

}


void FlameGun::damagePlayers(Game& game)
{
	std::vector<int> ids;
	Tank& main = game.world.getPlayer(game.world.myId);
	for (Tank& player : game.world.players)
	{
		if (player.team == main.team || player.id == game.world.myId)
			continue;
		if (Collision::inside(nullptr, damageHitbox, nullptr, player.damageHitbox, false))
		{
			ids.push_back(player.id);
		}
	}
	
	sendFire(game, ids);
}

void FlameGun::sendFire(Game& game, std::vector<int> ids)
{
	Message fire("fire");
	fire.addSimple(game.world.myId);
	fire.addSimple(firing);
	fire.add(ids);
	fire.addSimple(damage);
	game.client->addEvent(fire, false);
}

void FlameGun::createEmission()
{
	//create flame
	float flameSpeed = 30;
	ParticalSystem::Properties flameProp;
	flameProp.color = Interpolator(glm::vec3(1.0f, 0.8f, 0.2f), glm::vec3(1,0,0));
	flameProp.color.addValue(glm::vec3(1.0, 0.1, 0.0), 0.25);
	flameProp.fade = Interpolator(0, 0);
	flameProp.fade.addValue(1, 0.1);
	flameProp.fade.addValue(0, 0.3);
	flameProp.scale = Interpolator(0.4, 1.5);
	flameProp.scale.addValue(0.9, 0.1);
	flameProp.speed = Interpolator(flameSpeed, 0);
	flameProp.speed.addValue(0.6 * flameSpeed, 0.1);
	flameProp.speed.addValue(0.4 * flameSpeed, 0.2);

	flameProp.faceCamera = true;
	flameProp.lifeTime = 120;
	flameProp.randomRotation = true;
	flameProp.texture = Mesh::loadTexture("Textures/Fire.png");
	flameProp.texGrid = 2;

	flame = ParticalSystem::Emission(glm::vec3(0, 0, 110), glm::vec3(0, 1, 0), false, 10, 4, 0, 0.6, true, flameProp);

	//create smoke
	float smokeSpeed = 20;
	ParticalSystem::Properties smokeProp;
	smokeProp.color = Interpolator(glm::vec3(0), glm::vec3(0));
	smokeProp.fade = Interpolator(0, 0);
	
	smokeProp.fade.addValue(0.2, 0.1);
	smokeProp.fade.addValue(0.3, 0.3);
	smokeProp.fade.addValue(0.5, 0.35);
	smokeProp.fade.addValue(0, 0.5);
	

	smokeProp.scale = Interpolator(1, 1.2);
	smokeProp.speed = Interpolator(smokeSpeed, 0);
	smokeProp.speed.addValue(0.6 * smokeSpeed, 0.3);
	smokeProp.speed.addValue(0.2 * smokeSpeed, 0.4);
	smokeProp.speed.addValue(0, 0.5);
	smokeProp.faceCamera = true;
	smokeProp.lifeTime = 120;
	smokeProp.randomRotation = true;
	smokeProp.texture = Mesh::loadTexture("Textures/smoke.png");
	smokeProp.texGrid = 5;

	smoke = ParticalSystem::Emission(glm::vec3(0, 0, 110), glm::vec3(0, 1, 0), false, 5, 4, 0.2, 0.8, false, smokeProp);
}

Item FlameGun::getUpgradeItem()
{
	return Item( 3, 3, 3);
}

Button FlameGun::getUpgradeButton(Item* item)
{
	return Button(Square(glm::vec3(0), 0.1, 0.1, "Textures/blank.png"),
		[this, item]()
		{
			ammo.duration += item->level;
		});
}
