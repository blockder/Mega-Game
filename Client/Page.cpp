#include"Page.h"


Page::Page(Lobby* lobby, int screenWidth, int screenHeight)
{
	this->lobby = lobby;
	this->screenWidth = screenWidth;
	this->screenHeight = screenHeight;
	aspectRatio = float(screenWidth) / screenHeight;

}

