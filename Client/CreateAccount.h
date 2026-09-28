#pragma once
#include"Page.h"
#include"Text.h"
#include"Timer.h"
#include"TextField.h"

class CreateAccount : public Page
{
public:
	TextField username;

	CreateAccount() = default;
	CreateAccount(Lobby* lobby, int screenWidth, int screenHeight);

	void update(GLFWwindow* window, float time) override;

	void draw(Shader& render3d, Shader& render2d) override;
private:
	int selectedField;
	
	void createButtons() override;
	
	
};