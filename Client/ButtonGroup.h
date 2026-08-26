#pragma once
#include"Button.h"
#include<deque>


class ButtonGroup
{
public:
	std::vector<Button*> buttons;

	void add(Button* button);
	void add(std::unique_ptr<Button>& button);
	void add(std::deque<std::unique_ptr<Button>>& buttons);
	

	void draw(Shader& render2d, float aspectRatio);

	void click(GLFWwindow* window, int screenWidth, int screenHeight);
	void doFunc(std::function<void(Button* button)> function);

	//lock operations
	void lock(int buttonId);
	void autoLock(GLFWwindow* window, int screenWidth, int screenHeight);
	void lockAll();
	void unlockAll();
private:
};