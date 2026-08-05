#pragma once
#include"Page.h"
#include"Text.h"
#include"Timer.h"

class CreateAccount : public Page
{
public:
	Text usernameField;

	CreateAccount() = default;
	CreateAccount(Lobby* lobby, int screenWidth, int screenHeight);

	void update(GLFWwindow* window, float time) override;

	void draw(Shader& render3d, Shader& render2d) override;
private:
	std::string username;
	float textHeight = 0.05;
	void createButtons() override;

	//update username
	Timer delTimer;
	bool firstDel;
	void updateUsername();
	void setUsername(std::string username);

	//fields
	Square usernameBackground;
	int selectedField;
	
	//marker
	Square marker;
	bool showMarker;
	Timer switchMarker;
};