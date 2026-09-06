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
	damageHitbox = Hitbox(glm::vec3(0), collider.hitbox.width, collider.hitbox.height, 3, "Textures/blank.png");
	damageHitbox.setOpacity(0.3);
	createEmission();

	//reset
	animationOn = false;
	firing = false;
	reload.time = 0;
}

std::unique_ptr<Gun> FlameGun::clone()
{
	return std::make_unique<FlameGun>(*this);
}

void FlameGun::draw(Shader& render3d, Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{
	model.draw(render3d, camera);
	//damageHitbox.draw(render3d, camera);

	auto start = std::chrono::high_resolution_clock::now();
	smoke.draw(partical, camera);
	flame.draw(partical, camera);
	auto end = std::chrono::high_resolution_clock::now();
	float ms = std::chrono::duration<float, std::milli>(end - start).count();
	std::cout << "draw:" << ms << std::endl;
}




void FlameGun::updateCenter(Tank& tank)
{
	Gun::updateCenter(tank);

	//update damage hitbox
	glm::vec3 localForward = model.rotation.rotate(glm::vec3(0, 0, -1));
	float forward = damageHitbox.scale.z + collider.hitbox.scale.z;
	damageHitbox.center = collider.hitbox.center + localForward * forward;

	//update emission
	flame.loc = collider.hitbox.center + localForward * 5.6f;
	smoke.loc = collider.hitbox.center + localForward * 5.6f;
	float currentSpeed = glm::max(glm::dot(tank.physics.velocity, localForward), 0.0f) + initialSpeed;
	flame.prop.speed = Interpolator(currentSpeed, 0.2 * currentSpeed);
	flame.prop.speed.addValue(0.4 * currentSpeed, 0.2);
	smoke.prop.speed = Interpolator(currentSpeed, 0.2 * currentSpeed);
	smoke.prop.speed.addValue(0.2 * currentSpeed, 0.6);
	


}

void FlameGun::updateRotation(Tank& tank)
{
	Gun::updateRotation(tank);

	//update damage hitbox
	damageHitbox.rotation = model.rotation;

	//update emission
	flame.direction = model.rotation.rotate(glm::vec3(0, 0, -1)); 
	smoke.direction = model.rotation.rotate(glm::vec3(0, 0, -1));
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
	auto start = std::chrono::high_resolution_clock::now();
	flame.integrate(1.0 / 20 / tickRatio);
	smoke.integrate(1.0 / 20 / tickRatio);
	auto end = std::chrono::high_resolution_clock::now();
	if (animationOn)
	{
		smoke.spawn();
		flame.spawn();
	}
	float ms = std::chrono::duration<float, std::milli>(end - start).count();
	std::cout << "integrate:" << ms << std::endl;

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
		return;
	}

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
		if (player.team == main.team)
			continue;
		if (Collision::inside(nullptr, damageHitbox, nullptr, player.damageHitbox, false))
		{
			ids.push_back(player.id);
		}
	}
	
}

void FlameGun::createEmission()
{
	//create flame
	ParticalSystem::Properties flameProp;
	flameProp.color = Interpolator(glm::vec3(1.0f, 0.8f, 0.2f), glm::vec3(1,0,0));
	flameProp.color.addValue(glm::vec3(1.0, 0.1, 0.0), 0.4);
	flameProp.fade = Interpolator(0, 0);
	flameProp.fade.addValue(1, 0.2);
	flameProp.fade.addValue(0.6, 0.6);
	flameProp.scale = Interpolator(0.4, 0.8);
	flameProp.scale.addValue(0.8, 0.5);
	flameProp.speed = Interpolator(initialSpeed, 0.2 * initialSpeed);
	flameProp.speed.addValue(0.4 * initialSpeed, 0.2);
	flameProp.faceCamera = true;
	flameProp.lifeTime = 120;
	flameProp.randomRotation = true;
	flameProp.texGrid = 2;
	flameProp.texture = Mesh::loadTexture("Textures/Fire.png");

	flame = ParticalSystem::Emission(glm::vec3(0, 0, 110), glm::vec3(0, 1, 0), 10, 3, 0, 0.6, true, flameProp);

	//create smoke
	ParticalSystem::Properties smokeProp;
	smokeProp.color = Interpolator(glm::vec3(0), glm::vec3(0));
	smokeProp.fade = Interpolator(0, 0);
	smokeProp.fade.addValue(0.7, 0.6);
	smokeProp.fade.addValue(0.5 , 0.3);
	smokeProp.scale = Interpolator(0.7, 1);
	smokeProp.speed = Interpolator(initialSpeed, 0.2 * initialSpeed);
	smokeProp.speed.addValue(0.2 * initialSpeed, 0.8);
	smokeProp.faceCamera = true;
	smokeProp.lifeTime = 120;
	smokeProp.randomRotation = true;
	smokeProp.texGrid = 5;
	smokeProp.texture = Mesh::loadTexture("Textures/smoke.png");

	smoke = ParticalSystem::Emission(glm::vec3(0, 0, 110), glm::vec3(0, 1, 0), 5, 3, 0.2, 0.8, false, smokeProp);
}

Item FlameGun::getUpgradeItem()
{
	return Item(3, 3);
}

Button FlameGun::getUpgradeButton(Item* item)
{
	return Button(Square(glm::vec3(0), 0.1, 0.1, "Textures/blank.png"),
		[this, item]()
		{

		});
}
