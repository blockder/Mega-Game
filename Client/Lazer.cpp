#include"Lazer.h"
#include"Game.h"
#include"EngineMath.h"
#include"Item.h"

Lazer::Lazer(Collider collider, Model gunModel, Model lazer, float turnAngle,int shootDelay, int reloadTime)
	:Gun(collider, gunModel, GunType::lazer, turnAngle)
{
	this->lazer = lazer;
	this->lazer.scale = glm::vec3(0.25, 0.25, 1);
	this->reloadTime = reloadTime;
	reloadTimeBonus = 0;
	pressSpace = false;

	//timers
	reload = Timer(reloadTime);
	reload.time = 0;
	this->shootDelay = Timer(shootDelay);
	this->shootDelay.time = 0;
	changeColor = Interpolator(glm::vec3(1.0f, 0.25f, 0.0f), glm::vec3(1));
	changeColor.addValue(glm::vec3(0.0f, 0.8f, 1.0f), 0.5);
	changeColor.t = 1;
	fade = Interpolator(1, 0);
	fade.addValue(1, 0.5);
	fade.t = 1;

	//sound
	lazerSound = Sound("Media/lazer_shot.wav", 1);
	lazerSound.setVolume(0.05);
}

std::unique_ptr<Gun> Lazer::clone()
{
	return std::make_unique<Lazer>(*this);
}

void Lazer::fire(Game& game)
{
	markPlayers(game.world, reload.time == 0);
	if (reload.step())
	{
		return;
	}
	if (game.menu.chat.writeMode)
		return;
	
	if(glfwGetKey(game.window, GLFW_KEY_SPACE) == GLFW_RELEASE && !pressSpace)
		return;
	if (!pressSpace)
	{
		pressSpace = true;
		shootDelay.reset();
	}
	
	if (shootDelay.step())
		return;
	

	//fire
	reload.reset();
	startAnimation();
	setLength(game.world);
	game.menu.ammoBar.setProgress(0);
	pressSpace = false;
	sendBullet(*game.client, game.world.myId, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), damage);
}

void Lazer::drawAnimation(Shader& effect3d, Shader& render2d, Shader& partical, Camera& camera)
{

	if (fade.t < 1)
	{
		lazer.draw(effect3d, camera);
	}
}

void Lazer::startAnimation()
{
	changeColor.t = 0;
	fade.t = 0;

	//transform
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	lazer.center = model.center + front * 5.1f + up * 0.14f;
	lazer.rotation = model.rotation;

	//sound
	lazerSound.setPos(lazer.center);
	lazerSound.play();
}

void Lazer::Animation(Bar& ammoBar, float tickRatio)
{
	//reload animation
	if (reload.time > 0)
	{
		ammoBar.addProgress(1.0 / reload.duration / tickRatio);
	}

	//shoot delay animation
	if (shootDelay.time > 0)
	{
		ammoBar.addProgress(-1.0 / shootDelay.duration / tickRatio);
	}


	//lazer animation
	if (fade.t < 1)
		lazerAnimation(tickRatio);
}

void Lazer::setLength(World& world)
{
	lazer.scale.z = 100.0f;
	glm::vec3 hit;
	if (world.hitMap(lazer.center, lazer.rotation.rotate(glm::vec3(0, 0, -1)), 100, hit))
	{
		lazer.scale.z = glm::distance(hit, lazer.center) / 2.0f;
	}
}

void Lazer::lazerAnimation(float tickRatio)
{
	//calculate step
	float step = 1.0 / 15 / tickRatio;
	if (changeColor.t > 0.5f)
		step /= 1.5;

	//change color
	glm::vec3 color = Interpolator::toVec(changeColor.interpolate(step));
	lazer.color = color;

	//change opacity
	float opacity = fade.interpolate(step)[0];
	lazer.opacity = opacity;
	
}

void Lazer::reset(Bar& ammoBar)
{
	shootDelay.time = 0;
	pressSpace = false;
	fade.t = 1;
	ammoBar.setProgress(1);
	/*reloadTime -= reloadTimeBonus;
	reloadTimeBonus = 0;
	reload.duration = reloadTime;*/
	reload.time = 0;
}
Button Lazer::getUpgradeButton(Item* item)
{
	return Button(Square(glm::vec3(0), 0.1, 0.1, "Textures/button.png"), [this, item]() {
		reloadTimeBonus += -5;
		reloadTime += -5;
		reload.duration = reloadTime;
		

		} );
}
Item Lazer::getUpgradeItem()
{
	return Item( 5, 4, 0);
}



