#include"TextButton.h"

TextButton::TextButton(Square square, std::string text, float height, float maxWidth, std::function<void()> onClick) : Button(square, onClick)
{
	this->text = Text(text, square.center, height, maxWidth);
}

void TextButton::draw(Shader& shaderProgram, float aspectRatio)
{
	square.draw(shaderProgram, aspectRatio);
	text.draw(shaderProgram, aspectRatio);
}

void TextButton::setPos(float x, float y)
{
	Button::setPos(x, y);
	text.setPos(square.center);
}
