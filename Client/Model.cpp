#include"Model.h"
#include"Camera.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>


Model::Model(const char* file, const char* texture) : Mesh(texture)
{
	loadModel(file);

	loadVBO();
}
Model::Model(const char* texture) : Mesh(texture)
{

}
std::vector<Model> Model::loadModels(const char* sourceFile, const char* texture)
{
	std::vector<Model> models;

	//check if file is valid
	std::ifstream file(sourceFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << sourceFile << std::endl;
		return models;
	}

	//go through line by line and generate vertices 
	std::vector<glm::vec2> texCoord;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> points;
	Model currentModel(texture);
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = split(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
			points.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));
		if (firstWord == "vt")
			texCoord.push_back(glm::vec2(std::stof(splitLine[1]), std::stof(splitLine[2])));
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			if (splitLine.size() == 5)
			{
				//triangle 1
				currentModel.vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[2], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[3], normals, texCoord, points));

				//triangle 2
				currentModel.vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[4], normals, texCoord, points));
			}
			else if (splitLine.size() == 4)
			{
				currentModel.vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[2], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
			}
		}

		//insert model
		if (firstWord == "o")
		{
			currentModel.loadVBO();
			models.push_back(currentModel);
			currentModel = Model(texture);
		}
	}

	//insert last model
	currentModel.loadVBO();
	models.push_back(currentModel);

	//erase first model
	models.erase(models.begin());
	
	return models;
}

void Model::loadModel(const char* sourceFile)
{
	//check if file is valid
	std::ifstream file(sourceFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << sourceFile << std::endl;
		return;
	}

	//go through line by line and generate vertices 
	std::vector<glm::vec2> texCoord;
	std::vector<glm::vec3> normals;
	std::string line;
	while(std::getline(file, line))
	{
		std::vector<std::string> splitLine = split(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
			points.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));
		if (firstWord == "vt")
			texCoord.push_back(glm::vec2(std::stof(splitLine[1]), std::stof(splitLine[2])));
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			if (splitLine.size() == 5)
			{
				//triangle 1
				vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[2], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[3], normals, texCoord, points));

				//triangle 2
				vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[4], normals, texCoord, points));
			}
			else if (splitLine.size() == 4)
			{
				vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[2], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
			}
		}
	}
}

std::vector<std::string> Model::split(std::string line, std::string delimiter)
{
	std::vector<std::string> words;
	while (line.find(delimiter) != std::string::npos)
	{
		int pos = line.find(delimiter);
		words.push_back(line.substr(0, pos));
		line.erase(0, pos + delimiter.size());
	}

	//add last word
	words.push_back(line);
	return words;
}
Vertex Model::readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points)
{
	std::vector<std::string> v_vt_vn = split(face, "/");
	glm::vec3 v = points[std::stoi(v_vt_vn[0]) -1];
	glm::vec2 vt = texCoord[std::stoi(v_vt_vn[1]) -1];
	glm::vec3 vn = normals[std::stoi(v_vt_vn[2]) -1];
	return Vertex(v, vn, glm::vec3(1), vt);
}

void Model::draw(Shader& shaderProgram, Camera& camera)
{
	shaderProgram.Active();

	//send camera matrix
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "camera"), 1, GL_FALSE, glm::value_ptr(camera.getMatrix()));

	//send camera location
	glUniform3fv(glGetUniformLocation(shaderProgram.id, "cameraLoc"), 1, glm::value_ptr(camera.location));

	Mesh::draw(shaderProgram);
}