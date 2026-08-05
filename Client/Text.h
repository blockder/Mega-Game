#pragma once
#include"Partical.h"
#include"FontChar.h"

class Text
{
public:
	std::string text;
	glm::vec3 center;
	float width;
	float height;

	Text() = default;
	Text(std::string text, glm::vec3 center, float height);
	static void loadChars(const char* file);

	void draw(Shader& render2d);
	void draw(Shader& effect3d, Camera& camera);

	void setPos(glm::vec3 pos);
	void setColor(glm::vec3 color);

private:
	static GLuint fontTexture;
	static std::vector<FontChar> fontChars;
	std::vector<Partical> array;
	
	float ImageSize = 320;
	void createArray();
	
	
};