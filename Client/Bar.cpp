#include"Bar.h"

Bar::Bar(glm::vec2 center, float width, float height, glm::vec3 color)
{
	this->center = center;
	this->width = width;
	this->height = height;
	t = 1;
	speed = 0;

	square = Square(glm::vec3(center, 0), width, height, "Textures/blank.png");
	square.setColor(color);

}

void Bar::setProgress(float t)
{
	if (t > 1)
		t = 1;
	if (t < 0)
		t = 0;
	this->t = t;
	square.width = width * t;
	square.scale.x = square.width;
	square.center.x = center.x * t + (center.x - width) * (1 - t);
}
void Bar::addProgress(float step)
{
	setProgress(t + step);
}

float Bar::getProgress()
{
	return t;
}
void Bar::progress()
{
	if (t == 0 && speed < 0 || t == 1 && speed > 0)
		return;
	setProgress(t + speed);
}
void Bar::draw(Shader& shaderProgram, float aspectRatio)
{
	square.draw(shaderProgram, aspectRatio);
}