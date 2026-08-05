#pragma once

struct FontChar
{
	int id;
	int x;
	int y;
	int width;
	int height;
	int xoffset;
	int yoffset;

	FontChar(int id, int x, int y, int width, int height, int xoffset, int yoffset)
	{
		this->id = id;
		this->x = x;
		this->y = y;
		this->width = width;
		this->height = height;
		this->xoffset = xoffset;
		this->yoffset = yoffset;
	}

};