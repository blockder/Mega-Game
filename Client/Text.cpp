#include"Text.h"
#include"Camera.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include"MyCompiler.h"



std::vector<FontChar> Text::fontChars;
GLuint Text::fontTexture;

void Text::loadChars(const char* sourceFile)
{

	//check if file is valid
	std::ifstream file(sourceFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << sourceFile << std::endl;
		return;
	}

	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];
		if (firstWord != "char")
			continue;
		int id = std::stoi(splitLine[1].substr(3));
		int x = std::stoi(splitLine[2].substr(2));
		int y = std::stoi(splitLine[3].substr(2));
		int width = std::stoi(splitLine[4].substr(6));
		int height = std::stoi(splitLine[5].substr(7));
		int xoffset = std::stoi(splitLine[6].substr(8));
		int yoffset = std::stoi(splitLine[7].substr(8));
		fontChars.push_back(FontChar(id, x, y, width, height, xoffset, yoffset));
	}

	//load texture
	fontTexture = Mesh::loadTexture("Textures/font_atlas.png");

}
Text::Text(std::string text, glm::vec3 center, float height, float maxWidth)
{
	this->text = text;
	this->height = height;
	this->maxWidth = maxWidth;
	color = glm::vec3(1);
	array.resize(text.length());
	


	createArray();
	setPos(center);

}

void Text::draw(Shader& render2d, float aspectRatio)
{
	for (Square& c : array)
	{
		c.draw(render2d, aspectRatio);
	}
}

void Text::draw(Shader& effect3d, Camera& camera)
{
	//calculate center of partical in view space
	glm::vec3 centerView = camera.inverseRotation * (center - camera.location);

	//calculate camera movement and projection
	Camera temp = camera;
	temp.rotation = glm::mat3(1);
	temp.inverseRotation = glm::mat3(1);
	temp.location = center - centerView;
	temp.updateState();

	for (Square& c : array)
	{
		c.draw(effect3d, temp);
	}
}

void Text::setPos(glm::vec3 pos)
{
	this->center = pos;
	float nextCharPos = pos.x - width;
	for (int i = 0; i < array.size(); i++)
	{
		Square& square = array[i];
		glm::vec3 newPos(nextCharPos + square.width, pos.y, pos.z);
		square.center = newPos;
		nextCharPos += square.width * 2;
	}
}


void Text::createArray()
{
	width = 0;

	//load char squares
	for (int i = 0; i < array.size(); i++)
	{
		int cNum = (int)text[i] - int(' ');
		if (cNum < 0)
			std::cout << "unrecognized char" << std::endl;

		FontChar& fc = fontChars[cNum];
		Square charSquare(glm::vec3(0, 0, 0), height * fc.width / fc.height, height, fontTexture);
		width += charSquare.width;

		//set texture coordinate
		charSquare.setUV(glm::vec2((float)fc.width / ImageSize, (float)fc.height / ImageSize),		//scale
			glm::vec2((float)fc.x / ImageSize, float(ImageSize - fc.y - fc.height) / ImageSize));	//offset

		array[i] = charSquare;
	}

	//max width
	if (width > maxWidth && maxWidth != 0)
	{
		float dec = maxWidth / width;
		for (Square& charSquare : array)
		{
			charSquare.setScale(charSquare.width * dec, charSquare.height * dec);
		}
		width = maxWidth;
	}

	
}
void Text::setColor(glm::vec3 color)
{
	this->color = color;
	for (Square& p : array)
	{
		p.setColor(color);
	}
}

void Text::setColor(glm::vec3 color, int word)
{
	int start, end;
	if (findWord(word, start, end))
	{
		for (int i = start; i < end; i++)
		{
			array[i].setColor(color);
		}
	}
}

void Text::changeText(std::string text)
{
	this->text = text;
	array.clear();
	array.resize(text.length());

	createArray();
	setPos(center);
	setColor(color);
}

bool Text::findWord(int wordNum, int& start, int& end)
{
	size_t startPos = 0;
	for (int i = 0; i < wordNum; i++)
	{
		startPos = text.find(' ', startPos + 1);
		if (startPos == std::string::npos)
			return false;
	}
	start = startPos;
	size_t endPos = text.find(' ', startPos + 1);
	if (endPos == std::string::npos)
		endPos = text.size() - 1;
	end = endPos;
	return true;
	
}
