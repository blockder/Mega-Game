#include "World.h"
#include"Hitbox.h"
#include"Model.h"
#include"RigidBody.h"
#include"Tank.h"
#include"EngineMath.h"
#include"TankBase.h"
#include"Gun.h"
#include"Pistol.h"
#include"Lazer.h"
#include"Sniper.h"
#include"Minigun.h"
#include"FlameGun.h"
#include"Camera.h"
#include"Collision.h"

std::unordered_map<int, Packet::MapInfo> World::mapList = {
	{1, Packet::MapInfo("Models/map1.obj", "Models/transform_map1.json", "Models/map1.mtl", glm::vec3(0, 0, 120), glm::vec3(0, 0, -120))},
	{2, Packet::MapInfo("Models/map2.obj", "Models/transform_map2.json", "Models/map2.mtl", glm::vec3(28, 9.5, 75), glm::vec3(-28, 9.5, -75))},
	{3, Packet::MapInfo("Models/map2.gltf", "Models/map2.bin", "nothing", glm::vec3(28, 9.5, 75), glm::vec3(-28, 9.5, -75))},
	{4, Packet::MapInfo("Models/map1.gltf", "Models/map1.bin", "nothing", glm::vec3(0, 0, 120), glm::vec3(0, 0, -120))},
};


World::World(float chunkSize, float aspectRatio, int mapId)
{
	collisionMap.reserve(100);
	players.reserve(20);
	chunks = Grid(chunkSize);
	myId = -1;
	killSound = Sound("Media/ding.wav", 1);
	this->mapInfo = mapList[mapId];

	//create team flags
	createTeamFlags();
	
	//pre load models
	loadModels();
	loadGuns(0.2, aspectRatio);
	loadBases(0.2);

}



void World::drawMap(Shader& render3d, Shader& cubemap, Camera& camera)
{
	//draw skybox
	skybox.drawSkyBox(cubemap, camera);

	//draw map
	for (Model& model : map)
	{
		model.draw(render3d, camera);
	}
	/*for (Hitbox& hitbox : collisionMap)
	{
		hitbox.draw(render3d, camera);
	}*/

	//draw landmines
	for (std::pair<const int, Model>& landmine : landmines)
	{
		landmine.second.draw(render3d, camera);
	}
}

void World::drawFlags(Shader& effect3d, Camera& camera)
{
	//draw flags
	red.draw(effect3d, camera);
	blue.draw(effect3d, camera);
}


void World::loadMap()
{
	loadMap(mapInfo.objName.c_str(), mapInfo.transformName.c_str(), mapInfo.materialsName.c_str());
}
void World::loadMap(const char* collisionMapFile, const char* transform, const char* materials)
{
	//load map
	//this->map = Model::loadModels(collisionMapFile, transform, materials);
	this->map = Model::load_glTF(collisionMapFile, transform);


	//load collision map
	for (Model& model : map)
	{
		this->collisionMap.push_back(model);
	}

	//load grid
	for (int i = 0; i < collisionMap.size(); i++)
	{
		Sphere boundingBox(collisionMap[i].center, collisionMap[i].getRadious());
		chunks.insert(boundingBox, i);
	}

	addFlagBases();

	//skybox
	skybox = CubeMap(glm::vec3(0), 10, "Textures/skybox/right.png", "Textures/skybox/left.png", "Textures/skybox/top.png",
		"Textures/skybox/bottom.png", "Textures/skybox/front.png", "Textures/skybox/back.png");

}

Model World::getModel(std::string name)
{
	for (Model& model : preloaded)
	{
		if (name == model.name)
			return model;
	}

	std::cout << "couldn't find model:"<< name << std::endl;
	return Model();
}

Tank& World::getPlayer(int playerId)
{
	for (Tank& player : players)
	{
		if (player.id == playerId)
			return player;
	}

	//if didn't find id return player
	//std::cout << "couldn't find player" << std::endl;
	return players[0];
}

Flag& World::getFlag(Packet::Team team)
{
	if (team == Packet::Team::blue)
		return blue;
	return red;
}

TankBase World::getBase(std::string baseName)
{
	for (TankBase& base : bases)
	{
		if (base.model.name == baseName)
		{
			TankBase newBase = base;
			newBase.model = Model(base.model);
			return newBase;
		}
	}

	std::cout << "base not found" << std::endl;
	return TankBase();
}

std::unique_ptr<Gun> World::getGun(std::string topname)
{
	for (std::unique_ptr<Gun>& gun : guns)
	{
		if (gun->model.name == topname)
		{
			std::unique_ptr<Gun> newGun = gun->clone();
			newGun->model = Model(gun->model);
			return newGun;
		}
	}

	std::cout << "gun not found" << std::endl;
	return nullptr;
}


void World::createTeamFlags()
{
	Hitbox flagHitbox(glm::vec3(0), 0.25, 1, 0.25, "Textures/blank.png");
	Square blueModel(glm::vec3(0), 0.5, 1, "Textures/blue_flag.png");
	Square redModel(glm::vec3(0), 0.5, 1, "Textures/red_flag.png");
	glm::vec3 respawnBlue = mapInfo.blueBase + glm::vec3(0, flagHitbox.scale.y + 0.5, 0);
	glm::vec3 respawnRed = mapInfo.redBase + glm::vec3(0, flagHitbox.scale.y + 0.5, 0);
	red = Flag(flagHitbox, redModel, Packet::Team::red, respawnRed);
	blue = Flag(flagHitbox, blueModel, Packet::Team::blue, respawnBlue);
	red.hitbox.center = respawnRed;
	red.model.center = respawnRed;
	blue.hitbox.center = respawnBlue;
	blue.model.center = respawnBlue;
}
void World::addFlagBases()
{
	Model blueBase = getModel("flagBase");
	blueBase.color = glm::vec3(0.1);
	blueBase.center = mapInfo.blueBase;
	blueBase.scale = glm::vec3(1.5);
	map.push_back(blueBase);

	Model redBase = getModel("flagBase");
	redBase.color = glm::vec3(0.1);
	redBase.center = mapInfo.redBase;
	redBase.scale = glm::vec3(1.5);
	map.push_back(redBase);
	
}

void World::loadModels()
{
	preloaded.push_back(Model("landmine", "Models/landmine.obj", "Textures/blank.png"));
	preloaded.push_back(Model("flagBase", "Models/flagBase.obj", "Textures/blank.png"));
	preloaded.push_back(Model("muzzle", "Models/muzzle_flash.obj", "Textures/muzzle_flash_texture.png"));
	preloaded.push_back(Model("laser", "Models/lazer.obj", "Textures/lazer.png"));
	preloaded.push_back(Model("pistolGun", "Models/pistolGun.obj", "Textures/blank.png"));
	preloaded.push_back(Model("lazerGun", "Models/lazerGun.obj", "Textures/blank.png"));
	preloaded.push_back(Model("sniperGun", "Models/sniperGun.obj", "Textures/blank.png"));
	preloaded.push_back(Model("minigun", "Models/minigun.obj", "Textures/blank.png"));
	preloaded.push_back(Model("flameGun", "Models/flameGun.obj", "Textures/blank.png"));
	preloaded.push_back(Model("base1", "Models/base1.obj", "Textures/blank.png"));
	preloaded.push_back(Model("base2", "Models/base2.obj", "Textures/blank.png"));
	preloaded.push_back(Model("base3", "Models/base3.obj", "Textures/blank.png"));
	preloaded.push_back(Model("base4", "Models/base4.obj", "Textures/blank.png"));
	preloaded.push_back(Model("base5", "Models/base5.obj", "Textures/blank.png"));
}

void World::loadGuns(float yoffset, float aspectRatio)
{
	//load guns
	Transform pistolT(glm::vec3(0, 0.23 + yoffset, -0.15), Quaternion());
	Hitbox pistolH(pistolT.position, 0.45, 0.25, 0.6, "Textures/blank.png");
	pistolH.opacity = 0.5;
	guns.push_back(std::make_unique<Pistol>(Pistol(Collider(pistolH, pistolT), getModel("pistolGun"), getModel("muzzle"), 2, 5, 8, 30)));

	Transform lazerT(glm::vec3(0, 0.3 + yoffset, -0.5), Quaternion());
	Hitbox lazerH(lazerT.position, 0.95, 0.3, 1.1, "Textures/blank.png");
	lazerH.opacity = 0.5;
	guns.push_back(std::make_unique<Lazer>(Lazer(Collider(lazerH, lazerT), getModel("lazerGun"), getModel("laser"), 2, 20, 160)));

	Transform sniperT(glm::vec3(0, 0.3 + yoffset, 0.15), Quaternion());
	Hitbox sniperH(sniperT.position, 0.8, 0.25, 0.7, "Textures/blank.png");
	sniperH.opacity = 0.5;
	Sniper sniper(Collider(sniperH, sniperT), getModel("sniperGun"), getModel("muzzle"), 2, 5, 60, 100);
	sniper.setCrossHair(aspectRatio);
	guns.push_back(std::make_unique<Sniper>(sniper));

	Transform minigunT(glm::vec3(0, 0.22 + yoffset, 0), Quaternion());
	Hitbox minigunH(pistolT.position, 0.7, 0.3, 0.9, "Textures/blank.png");
	minigunH.opacity = 0.5;
	guns.push_back(std::make_unique<Minigun>(Minigun(Collider(minigunH, minigunT), getModel("minigun"), getModel("muzzle"), 2, 30, 30, 160)));

	Transform flameGunT(glm::vec3(0, 0.45 + yoffset, 0), Quaternion());
	Hitbox flameGunH(flameGunT.position, 1.0, 0.45, 1.5, "Textures/blank.png");
	flameGunH.opacity = 0.5;
	guns.push_back(std::make_unique<FlameGun>(FlameGun(Collider(flameGunH, flameGunT), getModel("flameGun"), 2, 250, 20)));
}

void World::loadBases(float yoffset)
{
	//load bases
	Transform tb1(glm::vec3(0, -0.3 + yoffset, 0), Quaternion());
	Hitbox base1(tb1.position, 0.9, 0.33, 1.9, "Textures/blank.png");
	base1.opacity = 0.5;
	bases.push_back(TankBase(Collider(base1, tb1), getModel("base1"), 5, 100, 10, 17, Spring(300, 0.35, 40)));

	Transform tb2(glm::vec3(0, -0.37 + yoffset, 0), Quaternion());
	Hitbox base2(tb2.position, 1, 0.35, 2.1, "Textures/blank.png");
	base2.opacity = 0.5;
	bases.push_back(TankBase(Collider(base2, tb2), getModel("base2"), 8, 100, 8, 30, Spring(500, 0.5, 50)));

	Transform tb3(glm::vec3(0, -0.46 + yoffset, 0), Quaternion());
	Hitbox base3(tb3.position, 1.3, 0.43, 2.6, "Textures/blank.png");
	base3.opacity = 0.5;
	bases.push_back(TankBase(Collider(base3, tb3), getModel("base3"), 10, 70, 8, 50, Spring(600, 0.6, 50)));

	Transform tb4(glm::vec3(0, -0.5 + yoffset, 0), Quaternion());
	Hitbox base4(tb4.position, 1.1, 0.4, 2.0, "Textures/blank.png");
	base4.opacity = 0.5;
	bases.push_back(TankBase(Collider(base4, tb4), getModel("base4"), 10, 100, 8, 30, Spring(500, 0.6, 50)));

	Transform tb5(glm::vec3(0, -0.43 + yoffset, 0), Quaternion());
	Hitbox base5(tb5.position, 1.3, 0.4, 2.7, "Textures/blank.png");
	base5.opacity = 0.5;
	bases.push_back(TankBase(Collider(base5, tb5), getModel("base5"), 15, 70, 5, 70, Spring(600, 0.6, 80)));
}

void World::updateFlags()
{
	if (red.stolen)
	{
		Tank& player = getPlayer(red.holder);
		glm::vec3 up = player.physics.rotation.rotate(glm::vec3(0, 1, 0));
		red.hitbox.center = player.gun->collider.hitbox.center + up * (player.gun->collider.hitbox.height + red.hitbox.height + 1.5f);
		red.model.center = red.hitbox.center;
	}
	if (blue.stolen)
	{
		Tank& player = getPlayer(blue.holder);
		glm::vec3 up = player.physics.rotation.rotate(glm::vec3(0, 1, 0));
		blue.hitbox.center = player.gun->collider.hitbox.center + up * (player.gun->collider.hitbox.height + blue.hitbox.height + 1.5f);
		blue.model.center = blue.hitbox.center;
	}
}

bool World::hitMap(glm::vec3 loc, glm::vec3 ray, float maxDistance, glm::vec3& hit)
{
	// get all chunks to be checked
	std::vector<glm::vec3> chunkList = Math::chunkLine(loc, ray, chunks.chunkSize, maxDistance / chunks.chunkSize);

	float minDistance = maxDistance;
	bool hitMap = false;


	//for rach chunk
	for (int chunk = 0; chunk < chunkList.size(); chunk++)
	{
		std::vector<int> blocks = chunks.getData(chunkList[chunk]);

		//for each block in chunk
		for (int i = 0; i < blocks.size(); i++)
		{
			Mesh& block = collisionMap[blocks[i]];
			glm::vec3 possibleHit;
			if (block.touchRay(loc, ray, possibleHit))
			{
				float distance = glm::distance(loc, possibleHit);
				if (distance < minDistance)
				{
					minDistance = distance;
					hit = possibleHit;
					hitMap = true;
				}
			}
		}
	}
	return hitMap;
}

bool World::scanMap(glm::vec3 loc, float radius, glm::vec3& hit, glm::vec3& normal)
{
	// get all chunks to be checked
	int chunkRadius = int(radius / chunks.chunkSize) + 1;
	std::vector<glm::vec3> chunkList = Math::chunkSphere(loc, chunkRadius, chunks.chunkSize);
	float minDistance = chunkRadius * chunks.chunkSize;
	bool hitMap = false;

	
	//for each chunk
	for (int chunk = 0; chunk < chunkList.size(); chunk++)
	{
		std::vector<int> blocks = chunks.getData(chunkList[chunk]);

		//for each mesh in chunk
		for (int i = 0; i < blocks.size(); i++)
		{
			Hitbox& block = collisionMap[blocks[i]];
			Contact contact;
			if (Collision::insideSphere(nullptr, block, loc, radius, &contact))
			{
				float distance = radius - contact.penetration;
				bool groundNormal = glm::dot(glm::vec3(0, 1, 0), contact.normal) > 0.5f;
				if (distance < minDistance && groundNormal)
				{
					minDistance = distance;
					hit = contact.relBody;
					normal = contact.normal;
					hitMap = true;
				}
			}
		}
	}
	
	return hitMap;
}


