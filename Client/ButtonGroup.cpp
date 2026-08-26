#include"ButtonGroup.h"

void ButtonGroup::add(Button* button)
{
	buttons.push_back(button);
}
void ButtonGroup::add(std::unique_ptr<Button>& button)
{
	buttons.push_back(button.get());
}
void ButtonGroup::add(std::deque<std::unique_ptr<Button>>& buttons)
{
	for (std::unique_ptr<Button>& button : buttons)
		add(button);
}



void ButtonGroup::draw(Shader& render2d, float aspectRatio)
{
	for (Button*& button : buttons)
	{
		button->draw(render2d, aspectRatio);
	}
}
void ButtonGroup::click(GLFWwindow* window, int screenWidth, int screenHeight)
{
	for (Button*& button : buttons)
	{
		if(button->clicked(window, screenWidth, screenHeight))
			return;
	}
}
void ButtonGroup::doFunc(std::function<void(Button* button)> function)
{
	for (Button*& button : buttons)
	{
		function(button);
	}
}
void ButtonGroup::lock(int buttonId)
{
	for (Button*& button : buttons)
	{
		if (button->id == buttonId)
		{
			unlockAll();
			button->lock();
		}
	}
}

void ButtonGroup::autoLock(GLFWwindow* window, int screenWidth, int screenHeight)
{
	for (Button*& button : buttons)
	{
		if (button->clicked(window, screenWidth, screenHeight))
		{
			unlockAll();
			button->lock();
			return;
		}
	}
}

void ButtonGroup::unlockAll()
{
	for (Button*& button : buttons)
		button->unLock();
}
void ButtonGroup::lockAll()
{
	for (Button*& button : buttons)
		button->lock();
}
