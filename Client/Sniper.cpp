#include"Sniper.h"
#include"Tank.h"
#include"Camera.h"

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
	this->shootDelay = Timer(shootDelay);
	flashScale = Interpolator(0, 1);
	ultimateIcon = Square(glm::vec3(0.5, -0.5, 0), 0.1, 0.1, "Textures/button.png");
	ultimateIcon.setColor(glm::vec3(5));
	ultimateBar = Bar(glm::vec2(0.5, -0.6),0.1, 0.01, glm::vec3(0.45, 0.55, 1.00));
	ultimateBar.setProgress(0);
	ultimateActive = false;
}
std::unique_ptr<Gun> Sniper::clone()
{
	return std::make_unique<Sniper>(*this);
}
void Sniper::draw(Shader& render3d, Shader& effect, Shader& render2d, Camera& camera)
{
	//aim mode
	if (aimMode)
	{
		bigCrosshair.draw(render2d);
	}
	else
	{
		model.draw(render3d, camera);
		if (flashScale.t < 1)
		{
			muzzleFlash.draw(effect, camera);
		}
	}
	ultimateIcon.draw(render2d);
	ultimateBar.draw(render2d);

}

void Sniper::startAnimation()
{
	flashScale.t = 0;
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

	if (tank.health == 0)
		return;
	//rotate from keys
	Gun::movement(tank, window, time, camera);

	//camera movement
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	bool ableToShoot = shootDelay.time == 0 && ammo > 0;
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		camera.active = false;

		//first time click
		if (!leftClickMov)
		{
			camPos = Interpolator(camera.location, model.center);
			camRot = Interpolator(camera.rotation, glm::mat3(model.rotation.getMatrix()));
		}
		leftClickMov = true;

		//zoom in
		if (camPos.t < 1)
		{
			if (ableToShoot)
			{
				Interpolator::setArray(camPos.end, model.center);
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
	camera.location = model.center;
	camera.rotation = model.rotation.getMatrix();

	//aim turret
	glm::vec2 mouse = camera.getMouse(window);

	//reset the cursor
	camera.resetMouse(window);

	//get angles
	targetAngle += mouse * 10.0f;
	glm::vec2 speed = (targetAngle - crossAngle) * time * 4.0f;

	if (glm::length(speed) > 0.05)
	{
		glm::vec3 localUp(0, 1, 0);
		glm::vec3 side = rotation.rotate(glm::vec3(1, 0, 0));

		Quaternion rotX = Quaternion(localUp, -speed.x  * time);
		Quaternion rotY = Quaternion(side, speed.y * time);
	
		Quaternion nextRot = rotX * rotY * rotation;
		rotation = nextRot;
		crossAngle += speed;
	}
}
void Sniper::fire(Tank& tank, Network::Client& client, GLFWwindow* window)
{
	//ultimate load
	if (ultimateBar.getProgress() < 1)
	{
		ultimateBar.addProgress(1.0 / 60);
	}
	if (reload.step())
	{
		if (reload.time == 0)
		{
			ammo = maxAmmo;
			tank.ammoBar.setProgress(1);
		}
		return;
	}
	if (ultimateBar.getProgress() == 1 && !ultimateActive)
	{
		ultimateIcon.setColor(glm::vec3(1.0f));
		if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
		{
			ultimateIcon.setColor(glm::vec3(5));
			ultimateActive = true;
		}
	}
	
	if (shootDelay.step())
	{
		return;
	}
	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
		leftClickFire = true;
	if (!(leftClickFire && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE) && glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
		return;


	//fire
	ammo--;
	if (ammo == 0)
		reload.reset();
	else 
		shootDelay.reset();
	tank.ammoBar.setProgress((float)ammo / maxAmmo);
	leftClickFire = false;
	startAnimation();
	if (ultimateActive)
	{
		ultimateActive = false;
		ultimateBar.setProgress(0);
	}

	sendBullet(client, tank.id, model.center, model.rotation.rotate(glm::vec3(0, 0, -1)), -4);

}
void Sniper::muzzleFlash_animation(float tickRatio)
{
	glm::vec3 front = model.rotation.rotate(glm::vec3(0, 0, -1));
	glm::vec3 up = model.rotation.rotate(glm::vec3(0, 1, 0));
	muzzleFlash.center = model.center + front * 2.7f + up * 0.3f;
	muzzleFlash.rotation = model.rotation * Quaternion(0, -1, 0, 0);

	float step = 1.0 / 2 / tickRatio;
	muzzleFlash.scale = flashScale.interpolate(step)[0] * glm::vec3(1.5, 1.5, 0.5) * 2.0f;
}