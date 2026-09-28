#pragma once
#include"Square.h"
#include"FontChar.h"
#include<string>


class Text
{
public:
	std::string text;
	std::vector<Square> array;
	glm::vec3 center;
	float width;
	float height;
	float maxWidth;
	glm::vec3 color;

	Text() = default;
	Text(std::string text, glm::vec3 center, float height, float maxWidth);
	static void loadChars(const char* file);

	void draw(Shader& render2d, float aspectRatio);
	void draw(Shader& effect3d, Camera& camera);

	void setPos(glm::vec3 pos);
	void setColor(glm::vec3 color);
	void setColor(glm::vec3 color, int word);
	void changeText(std::string text);

private:
	static GLuint fontTexture;
	static std::vector<FontChar> fontChars;
	
	unsigned int ImageSize = 512;
	void createArray();
	bool findWord(int wordNum, int& start, int& end);
	
	
};