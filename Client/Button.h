#pragma once
#include"Square.h"
#include"functional"

class Button
{
public:
	int id;
	bool active;
	int lockGroup;
	bool enableEffect;
	Square square;
	std::function<void()> onClick;

	Button() = default;
	Button(Square square, std::function<void()> onClick);

	bool clicked(GLFWwindow* window, int screenWidth, int screenHeight);
	virtual void draw(Shader& shaderProgram);
	void lock();
	void unLock();

private:
	bool pressedInside;
	bool pressed;
	GLFWcursor* link_cursor;

	void changeColor(bool press);
};