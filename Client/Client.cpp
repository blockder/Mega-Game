#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include <iostream>
#include<glm/glm.hpp>
#include"Client.h"
#include"Mesh.h"
#include"Hitbox.h"
#include"Camera.h"
#include"RigidBody.h"
#include"Math.h"
#include"Collision.h"
#include"World.h"

//window settings
GLFWwindow* window;
int screenWidth = 800;
int screenHeight = 800;

//network settings
Network::Client client;

//game settings
int FPS = 60;
int TPS = 20;
Camera camera(screenWidth, screenHeight);



//functions
void gameTick(float time, World& world);
void frameTick(float time, World& world);
void draw(Shader& shaderProgram, World& world, Hitbox& hitbox, Hitbox& floor, Hitbox& floor2, Hitbox& floor3);

int main()
{
	//initialize glfw
	glfwInit();
	//specify the version of opengl
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//tel opengl we are using only core profile
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//create a glfwWindow with size and name
	window = glfwCreateWindow(screenWidth, screenHeight, "openGl", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "falied to create window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	gladLoadGL();

	//openGL settings
	glViewport(0, 0, screenWidth, screenHeight);
	glClearColor(0.3f, 0.5f, 0.5f, 1.0f);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//initiate network
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0)
		std::cout << "succesful initialization" << std::endl;
	else
		std::cout << "something went wrong with initialization" << std::endl;

	//connect to server
	//client.Connect("gifts-originally.gl.at.ply.gg:9041", 1);
	client.Connect("127.0.0.1:5555", 1);

	World world;
	

	Shader renderDefault("Shaders/default.vert", "Shaders/default.frag");
	Shader render3d("Shaders/render3d.vert", "Shaders/render3d.frag");
	camera.location.z = 2.0f;

	Hitbox hitbox(glm::vec3(0, 3 ,0 ), 0.5, 0.2, 0.5, "Textures/wood.png");
	Hitbox floorHB(glm::vec3(0,-1,0), 3.0, 0.2, 6.0, "Textures/wood.png");
	Hitbox floorHB2(glm::vec3(4.87,0.000,0), 2.5, 0.2, 1.5, "Textures/wood.png");
	Hitbox floorHB3(glm::vec3(8.45,1.175,0), 1.5, 0.2, 1.5, "Textures/wood.png");


	
	hitbox.rotation = Quaternion(glm::vec3(0,0,1), -0.5f);
	//floorHB.rotation = Quaternion(glm::vec3(1,0,0), -0.5f);
	floorHB2.rotation = Quaternion(glm::vec3(0,0,1), 0.5f);
	RigidBody r(1, &hitbox);
	RigidBody floor(0, &floorHB);
	RigidBody floor2(0, &floorHB2);
	RigidBody floor3(0, &floorHB3);
	//r.applyImpulse(glm::vec3(0,-0.5,0), r.geometry->center);
	
	//world
	//collision map
	world.addCollisionMap(floorHB);
	world.addCollisionMap(floorHB2);
	world.addCollisionMap(floorHB3);

	//dynamic objects
	world.dynamicObjects.push_back(r);

	//map
	world.map.push_back(hitbox);
	world.map.push_back(floorHB);
	world.map.push_back(floorHB2);
	world.map.push_back(floorHB3);



	//game loop
	double currentTime = 0, prevFrame = 0, prevTick = 0, lastSec = 0;
	int fpsCounter = 0;
	while (!glfwWindowShouldClose(window))
	{

		currentTime = glfwGetTime();

		//fps counter
		if (currentTime - lastSec > 1.0)
		{
			lastSec = currentTime;
			std::string title = "OPENGL FPS:" + std::to_string(fpsCounter);
			glfwSetWindowTitle(window, title.c_str());
			fpsCounter = 0;
		}

		//game tick
		if (currentTime - prevTick > 1.0 / TPS)
		{
			prevTick = currentTime;
			gameTick(1.0/TPS, world);
		}

		//frame tick
		if (currentTime - prevFrame > 1.0 / FPS)
		{
			prevFrame = currentTime;
			fpsCounter++;
			frameTick(1.0 / FPS, world);
			draw(render3d, world, hitbox, floorHB, floorHB2, floorHB3);
		}

		glfwPollEvents();
	}
	//disconnect client
	client.Disconnect();

	//close window, glfw, network
	glfwDestroyWindow(window);
	glfwTerminate();
	WSACleanup();
	return 0;
}

void gameTick(float time, World& world)
{
}
bool f = true;
void frameTick(float time, World& world)
{
	RigidBody& r = world.dynamicObjects[0];
	if(!f)
	r.addForce(glm::vec3(0,-1,0)*10.0f );

	
	if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS )
	{
		//r.addForce(r.geometry->rotation.rotate(glm::vec3(1, 0, 0)) * 1.0f);
		r.velocity.x = 1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS )
	{
		//r.addForce(r.geometry->rotation.rotate(glm::vec3(1, 0, 0)) * 1.0f);
		r.velocity.x = -1.0f;
	}
	if (glfwGetKey(window, GLFW_KEY_G) == glfwGetKey(window, GLFW_KEY_F))
		r.velocity.x = 0.0f;

	if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS)
	{
		f = false;
	}
	if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
	{
		r.applyImpulse(glm::vec3(0,1,0) * 0.1f, r.geometry->worldSpace(glm::vec3(-1,0,0)));
	}
	if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
	{
		Collision::globalContacts.push_back(Contact(&world.collisionMap[1], &r, glm::vec3(0,1,0), 0.002f, r.geometry->worldSpace(glm::vec3(0.5,-0.2,0))));
	}


	r.integrate(time);

	Collision::inside(r, world.collisionMap[0]);
	Collision::inside(r, world.collisionMap[1]);
	Collision::inside(r, world.collisionMap[2]);
	
	
	Collision::applyCollision();
	
	
	camera.move(window);
}

void draw(Shader& shaderProgram, World& world, Hitbox& hitbox, Hitbox& floor, Hitbox& floor2, Hitbox& floor3)
{
	// Clean the back buffer and assign the new color to it
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	hitbox.draw(shaderProgram, camera);
	floor.draw(shaderProgram, camera);
	floor2.draw(shaderProgram, camera);
	floor3.draw(shaderProgram, camera);

	

	// display what was drawn
	glfwSwapBuffers(window);
}

