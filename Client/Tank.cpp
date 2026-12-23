#include"Tank.h"
#include"Client.h"
#include"Pistol.h"
#include"Lazer.h"
#include"Camera.h"
#include"Sniper.h"
#include"Flag.h"
#include"Shop.h"
#include"game.h"
#include<memory>


Tank::Tank(std::string name, TankBase base, std::unique_ptr<Gun> gun, int id, bool modifable, Flag& flag, glm::vec3 tankColor)
{
	//properties
	this->id = id;
	this->team = flag.team;
	this->name = name;
	health = base.maxHealth;
	this->base = base;
	this->gun = std::move(gun);
	this->base.model.color = tankColor;
	this->gun->model.color = tankColor;
	Hitbox& baseHitbox = base.collider.hitbox;
	Hitbox& topHitbox = this->gun->collider.hitbox;
	damageHitbox = Hitbox(baseHitbox.center + glm::vec3(0, topHitbox.height + extraHeight, 0), baseHitbox.width, baseHitbox.height + topHitbox.height + extraHeight,
		baseHitbox.depth, "Textures/blank.png");
	spacePress = false;

	//visual
	render = true;
	glow = false;
	glm::vec3 respawnPoint = flag.base + glm::vec3(0, -flag.hitbox.height + 3, 0);
	deathAnimation = DeathAnimation(this, 40, 30, 100, 80, tankColor, respawnPoint);
	nameTag = Text(name, physics.center + glm::vec3(0,2.5,0), 0.2, 0);
	nameTag.setColor(glm::vec3(1, 0, 0));
	if (team == Packet::Team::blue)
		nameTag.setColor(glm::vec3(0, 0, 1));

	//physics
	std::vector<Collider*> colliders = { &Tank::base.collider, &Tank::gun->collider };
	physics = RigidBody(respawnPoint, base.mass, colliders, modifable);
	this->base.initializeWheels();

	//game stats
	this->killCount = 0;
	landmines = 0;
	landmineTimer = Timer(40);

}

void Tank::draw(Shader& render3d, Camera& camera)
{
	if (render)
	{
		base.model.draw(render3d, camera);
		gun->draw(render3d, camera);
		//base.collider.hitbox.draw(render3d, camera);
		//gun->collider.hitbox.draw(render3d, camera);

		/*for (Wheel& wheel : base.wheels)
		{
			if (wheel.onGround)
			wheel.shit.draw(render3d, camera);
		}*/

	}
}

void Tank::drawOutline(Shader& effect3d, Camera& camera, bool xray)
{
	if (glow)
	{
		base.model.drawOutline(effect3d, camera, glm::vec3(1), 1.05, xray);
		gun->model.drawOutline(effect3d, camera, glm::vec3(1), 1.05, xray);
	}
}

void Tank::setCenter(glm::vec3 center)
{
	physics.center = center;
	physics.updateGeometry();
	damageHitbox.center = base.collider.hitbox.center + glm::vec3(0, gun->collider.hitbox.height + extraHeight, 0);
	glm::vec3 modelCenter = base.collider.hitbox.center + physics.rotation.rotate(glm::vec3(0, 1, 0) * base.collider.hitbox.height);
	base.model.center = modelCenter;
	gun->updateCenter(*this);
	
	nameTag.setPos(center + physics.rotation.rotate(glm::vec3(0,1,0)) * 2.5f);
}
void Tank::setRotation(Quaternion rotation)
{
	physics.rotation = rotation;
	physics.updateGeometry();
	damageHitbox.rotation = rotation;
	base.model.rotation = rotation;
	gun->updateRotation(*this);
}
void Tank::movement(Game& game, float time)
{
	base.movement(game.window, time, physics, game.world);

	if(!game.menu.chat.writeMode)
	gun->movement(*this, game.window, time, game.camera);
	
	//set model state
	setCenter(physics.center);
	setRotation(physics.rotation);

	if (glfwGetKey(game.window, GLFW_KEY_K) == GLFW_PRESS && health > 0 && !game.menu.chat.writeMode )
	{
		health = 0;

		Message msg("player");
		msg.addSimple(game.world.myId);
		msg.add("health");
		msg.addSimple(health);
		game.client->addEvent(msg, false);
	}
	
}

void Tank::sendTank(Network::Client& client)
{
	Hitbox& baseHitbox = base.collider.hitbox;
	Hitbox& topHitbox = gun->collider.hitbox;
	Packet::Hitbox baseHB(baseHitbox.center, baseHitbox.rotation, baseHitbox.width, baseHitbox.height, baseHitbox.depth);
	Packet::Hitbox topHB(topHitbox.center, topHitbox.rotation, topHitbox.width, topHitbox.height, topHitbox.depth);
	

	//make message
	Message output("player");
	output.addSimple(0);
	output.add("new player");
	output.addSimple(baseHB);
	output.addSimple(topHB);
	output.add(name);
	output.addSimple(physics.center);
	output.add(base.model.name);
	output.add(gun->model.name);
	output.addSimple(team);
	output.addSimple(health);
	output.addSimple(base.model.color);
	client.addEvent(output, false);

}

void Tank::sendMovement(Network::Client& client)
{
	if (id == -1)
		return;
	Packet::BodyState bodyState(physics.center, physics.rotation, physics.velocity, physics.angularVelocity);

	
	Message output("player");
	output.addSimple(id);
	output.add("movement");
	output.addSimple(bodyState);
	output.addSimple(gun->rotation);
	output.addSimple(gun->collider.hitbox.center);
	output.addSimple(base.collider.hitbox.center);
	client.addUpdate(output);
}



void Tank::interpolate(float step)
{
	if (tsPos.valueSize == 0 || tsRot.valueSize == 0 || tsGunRot.valueSize == 0)
		return;

	//interpolate
	glm::vec3 pos = Interpolator::toVec(tsPos.interpolate(step));
	Quaternion rotation = Interpolator::toQuat(tsRot.interpolate(step));
	Quaternion gunRotation = Interpolator::toQuat(tsGunRot.interpolate(step));

	gun->rotation = gunRotation;
	setCenter(pos);
	setRotation(rotation);

}

void Tank::fire(Game& game)
{
	gun->fire(game);

	//poop llandmines
	poopLandmine(game.world, game.window, *game.client, game.menu);
}

bool Tank::xrayMode()
{
	if (gun->type != GunType::sniper)
	{
		return false;
	}

	Sniper* sniper = (Sniper*)(gun.get());
	return sniper->ultimateActive;
}
void Tank::poopLandmine(World& world, GLFWwindow* window, Network::Client& client, UI& menu)
{
	if (landmineTimer.step())
		return;
	if (glfwGetKey(window, GLFW_KEY_7) == GLFW_RELEASE)
		return;
	if (landmines == 0)
		return;
	glm::vec3 loc;
	if(!world.hitMap(physics.center, glm::vec3(0, -1, 0), 100, loc))
		return;

	//poop landmine
	landmines--;
	landmineTimer.reset();
	menu.bombs.changeText( std::to_string(landmines));
	menu.shop.items[3].addLevels(-1);


	//send message to server
	Message output("create landmine");
	output.addSimple(id);
	output.addSimple(team);
	output.addSimple(loc);
	client.addUpdate(output);


}

