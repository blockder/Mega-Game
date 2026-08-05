#pragma once
#include"Button.h"
#include"Text.h"

class TextButton : public Button
{
public:
	Text text;

	TextButton() = default;
	TextButton(Square square, std::string text, std::function<void()> onClick);

	void draw(Shader& shaderProgram) override;

	void setPos(float x, float y);
};