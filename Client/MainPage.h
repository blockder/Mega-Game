#pragma once
#include"Page.h"
#include"Text.h"

class MainPage : public Page
{
public:
	MainPage(Lobby* lobby, int screenWidth, int screenHeight);

	void update(GLFWwindow* window, float time) override;

	void draw(Shader& render3d, Shader& render2d) override;

private:
	Text hello;
	ButtonGroup navigate;
	void createButtons() override;
	void sendPlayer();

};