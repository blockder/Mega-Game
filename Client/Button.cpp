#include"Button.h"
#include"EngineMath.h"

Button::Button(Square square, int screenWidth, int screenHeight, std::function<void()> onClick)
{
	this->square = square;
	active = true;
	lockGroup = -1;
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	this->onClick = onClick;
	pressed = false;
	pressedInside = false;
	link_cursor = glfwCreateStandardCursor(GLFW_POINTING_HAND_CURSOR);
}

bool Button::clicked(GLFWwindow* window)
{
	if (!active)
		return false;

	glm::vec2 mousePos = getMouse(window);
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
	if (inside)
	{
		glfwSetCursor(window, link_cursor);
	}
	

	return false;
}

void Button::draw(Shader& shaderProgram)
{
	square.draw(shaderProgram);
}

void Button::changeColor(bool press)
{
	if(press)
		square.setColor(glm::vec3(2.5f));
	else
		square.setColor(glm::vec3(1.0f));
}

glm::vec2 Button::getMouse(GLFWwindow* window)
{
	double mouseX, mouseY;
	glfwGetCursorPos(window, &mouseX, &mouseY);

	//step 1 normalize
	mouseX /= screenWidth;
	mouseY /= screenHeight;

	//step 2 multiply
	mouseX *= 2;
	mouseY *= -2;

	//step 3 move
	mouseX -= 1;
	mouseY += 1;

	return glm::vec2(mouseX, mouseY);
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