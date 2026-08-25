#pragma once
#include"Square.h"
#include"functional"

class Button
{
public:
	int id;
	bool active;
	bool enableEffect;
	Square square;

	Button() = default;
	Button(Square square, std::function<void()> onClick);

	virtual void setPos(float x, float y);
	bool clicked(GLFWwindow* window, int screenWidth, int screenHeight);
	virtual void draw(Shader& shaderProgram, float aspectRatio);
	void lock();
	void unLock();

private:
	std::function<void()> onClick;
	bool pressedInside;
	bool pressed;
	GLFWcursor* link_cursor;

	void changeColor(bool press);
};