#include"TextButton.h"

TextButton::TextButton(Square square, std::string text, std::function<void()> onClick) : Button(square, onClick)
{
	this->text = Text(text, square.center, square.height - 0.01);
}

void TextButton::draw(Shader& shaderProgram)
{
	square.draw(shaderProgram);
	text.draw(shaderProgram);
}

void TextButton::setPos(float x, float y)
{
	square.center = glm::vec3(x, y, 0);
	text.setPos(square.center);
}
