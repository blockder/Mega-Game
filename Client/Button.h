#pragma once
#include"Square.h"
#include"functional"

class Button
{
public:
	bool active;
	int lockGroup;
	Square square;
	std::function<void()> onClick;

	Button() = default;
	Button(Square square, int screenWidth, int screenHeight, std::function<void()> onClick);

	bool clicked(GLFWwindow* window);
	void draw(Shader& shaderProgram);
	void lock();
	void unLock();

private:
	int screenWidth;
	int screenHeight;
	bool pressedInside;
	bool pressed;
	GLFWcursor* link_cursor;

	void changeColor(bool press);
	glm::vec2 getMouse(GLFWwindow* window);
};