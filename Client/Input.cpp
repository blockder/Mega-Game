#include"Input.h"

int Input::scroll;
int Input::key;
int Input::character;

void Input::scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	scroll = yoffset;
}

void Input::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (action == GLFW_RELEASE)
	{
		Input::key = -1;
		return;
	}

	Input::key = key;
	return;
}

void Input::character_callback(GLFWwindow* window, unsigned int codepoint)
{
	character = codepoint;
}
