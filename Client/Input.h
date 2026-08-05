#pragma once
#include<GLFW/glfw3.h>
#include<vector>
#include<string>
#include<iostream>

class Input
{
public:
	//scroll
	static int scroll;
	static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

	//key
	static int key;
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);

	static int character;
	static void character_callback(GLFWwindow* window, unsigned int codepoint);
private:

};