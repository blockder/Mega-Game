#include"Lazer.h"
#include"Game.h"
#include"EngineMath.h"
#include"Item.h"

Lazer::Lazer(Collider collider, Model gunModel, Model lazer, World* world, float turnAngle,int shootDelay, int reloadTime)
	:Gun(collider, gunModel, GunType::lazer, turnAngle)
{
	this->lazer = lazer;
	this->lazer.scale = glm::vec3(0.25, 0.25, 1);
	this->reloadTime = reloadTime;
	this->world = world;
	reloadTimeBonus = 0;
	pressSpace = false;

	//timers
	reload = Timer(reloadTime);
	reload.time = 0;
	this->shootDelay = Timer(shootDelay);
	this->shootDelay.time = 0;
	fade = Interpolator(1, 0);
	fade.t = 1;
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
	game.menu.ammoBar.setProgress(0);
	pressSpace = false;
	sendBullet(*game.client, game.world.myId, collider.hitbox.center, model.rotation.rotate(glm::vec3(0, 0, -1)), damage);
}

void Lazer::draw(Shader& render3d, Shader& effect3d, Shader& render2d, Camera& camera)
{
	model.draw(render3d, camera);

	if (fade.t < 1)
	{
		lazer.draw(effect3d, camera);
	}
}

void Lazer::startAnimation()
{
	animationPhase = 1;
	changeColor = Interpolator(glm::vec3(1.0f, 0.25f, 0.0f), glm::vec3(0.0f, 0.8f, 1.0f));
	fade.t = 0;
	lazer.setOpacity(1);
	setLength();

	//transform
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	lazer.center = model.center + front * 4.7f + up * 0.14f;
	lazer.rotation = model.rotation;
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

void Lazer::setLength()
{
	lazer.scale.z = 100.0f;
	glm::vec3 hit;
	if (world->hitMap(model.center, model.rotation.rotate(glm::vec3(0, 0, -1)), hit))
	{
		lazer.scale.z = glm::distance(hit, model.center);
	}
}

void Lazer::lazerAnimation(float tickRatio)
{

	//change color
	float step = 1.0 / 15 / tickRatio;
	if (animationPhase == 2)
		step /= 1.5;
	glm::vec3 color = Interpolator::toVec(changeColor.interpolate(step));
	lazer.setColor(color);

	//switch to second phase
	if (animationPhase == 1 && changeColor.t == 1)
	{
		changeColor = Interpolator(Interpolator::toVec(changeColor.end), glm::vec3(1));
		animationPhase = 2;
	}

	//change opacity
	if (animationPhase == 2)
	{
		float opacity = fade.interpolate(step)[0];
		lazer.setOpacity(opacity);
	}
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
	return Item(5, 4);
}



