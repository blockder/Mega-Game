#pragma once
#include"Text.h"
#include"Square.h"
#include"Timer.h"


class TextField
{
public:
	glm::vec3 center;
	float height;
	float width;
	std::string input;
	Text inputDisplay;
	Square background;

	TextField() = default;
	TextField(glm::vec3 center, float width, float height, size_t maxCharacters, int timers);

	void update();

	void draw(Shader& render2d, float aspectRatio);

	void clear();
private:
	size_t maxCharacters;
	Timer delTimer;
	bool firstDel;
	Square marker;
	Timer markerTimer;
	bool showMarker;
};