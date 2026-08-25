#include"Button.h"
#include"EngineMath.h"

Button::Button(Square square, std::function<void()> onClick)
{
	id = -1;
	this->square = square;
	active = true;
	this->onClick = onClick;
	pressed = false;
	pressedInside = false;
	enableEffect = true;
	link_cursor = glfwCreateStandardCursor(GLFW_POINTING_HAND_CURSOR);
}

void Button::setPos(float x, float y)
{
	square.center = glm::vec3(x, y, 0);
}
bool Button::clicked(GLFWwindow* window, int screenWidth, int screenHeight)
{
	if (!active)
		return false;

	glm::vec2 mousePos = Math::getMouse(window, screenWidth, screenHeight);
	bool inside = square.inside(mousePos);


	//if already pressed amd mouse released
	if (pressed && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE)
	{
		pressed = false;
		changeColor(false);
		if (pressedInside)
		{
			pressedInside = false;
			if (inside)
			{
				onClick();
				return true;
			}
		}
	}
	
	//if not pressed and mouse press
	if (!pressed  && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
	{
		pressed = true;
		if (inside)
		{
			pressedInside = true;
			changeColor(true);
		}
		
	}

	//set cursor
	if (inside && enableEffect)
	{
		glfwSetCursor(window, link_cursor);
	}
	

	return false;
}

void Button::draw(Shader& shaderProgram, float aspectRatio)
{
	square.draw(shaderProgram, aspectRatio);
}

void Button::changeColor(bool press)
{
	if (!enableEffect)
		return;
	if(press)
		square.setColor(glm::vec3(2.5f));
	else
		square.setColor(glm::vec3(1.0f));
}



void Button::lock()
{
	active = false;
	changeColor(true);
}

void Button::unLock()
{
	active = true;
	changeColor(false);
}