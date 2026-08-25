#pragma once
#include"Button.h"
#include"TextButton.h"
#include"ButtonGroup.h"


class Lobby;
class Page
{
public:

	Page(Lobby* lobby, int screenWidth, int screenHeight);

	virtual void update(GLFWwindow* window, float time) = 0;

	virtual void draw(Shader& render3d, Shader& render2d) = 0;
protected:
	std::deque<std::unique_ptr<Button>> buttons;
	Lobby* lobby;
	int screenWidth;
	int screenHeight;
	float aspectRatio;

	virtual void createButtons() = 0;

};