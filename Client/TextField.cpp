#include"TextField.h"
#include"Input.h"

TextField::TextField(glm::vec3 center, float width, float height, size_t maxCharacters, int timers)
{
	this->center = center;
	this->width = width;
	this->height = height;
	this->maxCharacters = maxCharacters;

	inputDisplay = Text("", center, height, width);
	inputDisplay.setColor(glm::vec3(0));
	background = Square(center, width, height, "Textures/blank.png");

	//delete
	delTimer = Timer(timers);
	firstDel = true;

	//marker
	marker = Square(center + glm::vec3(-width, 0, 0), 0.005, height, "Textures/blank.png");
	marker.setColor(glm::vec3(0));
	markerTimer = Timer(timers);
	showMarker = false;
}

void TextField::update()
{

	int character = Input::character;
	int key = Input::key;

	//write
	if (character <= 126 && character >= 32 && input.size() < maxCharacters)
	{
		input.push_back(char(character));
		inputDisplay.changeText(input);
		inputDisplay.setPos(glm::vec3(background.center.x - background.width + inputDisplay.width, background.center.y, background.center.z));
		marker.center.x = background.center.x - background.width + inputDisplay.width * 2;
	}

	//delete
	if (key == GLFW_KEY_BACKSPACE && input.size() > 0)
	{
		if (!delTimer.step() || firstDel)
		{
			firstDel = false;
			input.pop_back();
			inputDisplay.changeText(input);
			inputDisplay.setPos(glm::vec3(background.center.x - background.width + inputDisplay.width, background.center.y, background.center.z));
			marker.center.x = background.center.x - background.width + inputDisplay.width * 2;
		}
	}
	else if (key == -1)
	{
		firstDel = true;
		delTimer.reset();
	}

	//switch marker
	if (!markerTimer.step())
	{
		markerTimer.reset();
		showMarker = !showMarker;
	}
}

void TextField::draw(Shader& render2d, float aspectRatio)
{
	background.draw(render2d, aspectRatio);
	inputDisplay.draw(render2d, aspectRatio);

	if (showMarker)
		marker.draw(render2d, aspectRatio);
}

void TextField::clear()
{
	input.clear();
	inputDisplay.changeText("");
}