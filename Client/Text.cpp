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
	fontTexture = Mesh::loadTexture("Textures/text.png");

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
	for (Partical& c : array)
	{
		c.square.draw(render2d, aspectRatio);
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

	for (Partical& c : array)
	{
		c.square.draw(effect3d, temp);
	}
}

void Text::setPos(glm::vec3 pos)
{
	this->center = pos;
	float nextCharPos = pos.x - width;
	for (int i = 0; i < array.size(); i++)
	{
		Square& square = array[i].square;
		glm::vec3 newPos(nextCharPos + square.width, pos.y, pos.z);
		array[i].setPos(newPos);
		nextCharPos += square.width * 2;
	}
}


void Text::createArray()
{
	width = 0;
	for (int i = 0; i < array.size(); i++)
	{
		int cNum = (int)text[i] - int(' ');
		if (cNum < 0)
			std::cout << "unrecognized char" << std::endl;

		FontChar& fc = fontChars[cNum];

		Square cSquare(glm::vec3(0, 0, 0), height * fc.width / 34 , height * fc.height / 34 , fontTexture);
		width += cSquare.width;

		//find texture coordinate
		glm::vec2 bl(fc.x , (ImageSize - fc.y - fc.height));
		glm::vec2 br(fc.x + fc.width, ImageSize - fc.y - fc.height);
		glm::vec2 tr(fc.x + fc.width, ImageSize - fc.y);
		glm::vec2 tl(fc.x , ImageSize - fc.y);

		//change UV
		cSquare.vertices[0].texCoord = tl / ImageSize;
		cSquare.vertices[1].texCoord = tr / ImageSize;
		cSquare.vertices[2].texCoord = br / ImageSize;
		cSquare.vertices[3].texCoord = br / ImageSize;
		cSquare.vertices[4].texCoord = bl / ImageSize;
		cSquare.vertices[5].texCoord = tl / ImageSize;

		cSquare.Mesh::loadVBO();

		array[i] = Partical();
		array[i].square = cSquare;
	}

	//max width
	if (width > maxWidth && maxWidth != 0)
	{
		float dec = maxWidth / width;
		for (Partical& pc : array)
		{
			pc.square.setScale(pc.square.width * dec, pc.square.height * dec);
		}
		width = maxWidth;
	}

	
}
void Text::setColor(glm::vec3 color)
{
	this->color = color;
	for (Partical& p : array)
	{
		p.square.setColor(color);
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

