#pragma once
#include"GLFW/glfw3.h"
#include<iostream>

class MouseScroll
{
public:
	static double deltaScroll;


	static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
	{
		deltaScroll = yoffset;
	}
};