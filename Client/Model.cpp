#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include"Model.h"
#include"Camera.h"
#include"MyCompiler.h"
#include"Math.h"


Model::Model(const char* file, const char* transformFile, const char* texture) : Mesh(texture)
{
	loadModel(file, transformFile);

	loadVBO();
}
Model::Model(const char* texture) : Mesh(texture)
{

}


std::vector<Model> Model::loadModels(const char* sourceFile, const char* transformFile,  const char* materialFile)
{
	//get transforms 
	std::vector<TransformMesh> transforms = getTransforms(transformFile);

	//get materials
	std::vector<Material> materials = getMaterials(materialFile);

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
	Model currentModel;
	glm::vec3 currentScale = glm::vec3(1);
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
		{
			glm::vec3 point(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3]));
			point = currentScale *  point;
			points.push_back(point);
			currentModel.points.push_back(point);
		}
		if (firstWord == "vt")
			texCoord.push_back(glm::vec2(std::stof(splitLine[1]), std::stof(splitLine[2])));
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			//triangle 1
			currentModel.vertices.push_back(MyCompiler::readFace(splitLine[1], normals, texCoord, points));
			currentModel.vertices.push_back(MyCompiler::readFace(splitLine[2], normals, texCoord, points));
			currentModel.vertices.push_back(MyCompiler::readFace(splitLine[3], normals, texCoord, points));
			if (splitLine.size() == 5)
			{

				//triangle 2
				currentModel.vertices.push_back(MyCompiler::readFace(splitLine[1], normals, texCoord, points));
				currentModel.vertices.push_back(MyCompiler::readFace(splitLine[3], normals, texCoord, points));
				currentModel.vertices.push_back(MyCompiler::readFace(splitLine[4], normals, texCoord, points));
			}
		}

		//insert model
		if (firstWord == "o")
		{
			currentModel.loadVBO();
			models.push_back(currentModel);
			currentModel = Model("Textures/blank.png");
			std::string currentName = splitLine[1];

			//set transform
			for (TransformMesh& t : transforms)
			{
				if (t.name == currentName)
				{
					currentModel.center = t.position;
					currentModel.rotation = Quaternion(t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w);
					currentScale = t.scale;
					break;
				}
			}
		}

		//load material
		if (firstWord == "usemtl")
		{
			std::string materialName = splitLine[1];
			Material mat;

			//find material
			for (Material& matS : materials)
			{
				if (matS.name == materialName)
				{
					mat = matS;
					break;
				}
			}

			//load texture
			currentModel.setTexture(mat.textureName.c_str());
		}
	}

	//insert last model
	currentModel.loadVBO();
	models.push_back(currentModel);

	//erase first model
	models.erase(models.begin());

	
	return models;
}

void Model::loadModel(const char* sourceFile, const char* transformFile)
{
	//get transform
	TransformMesh t = getTransforms(transformFile)[0];
	this->center = t.position;
	this->rotation = Quaternion(t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w);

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
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
		{
			points.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));
			points.back() *= t.scale;
		}
		if (firstWord == "vt")
			texCoord.push_back(glm::vec2(std::stof(splitLine[1]), std::stof(splitLine[2])));
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			//triangle 1
			vertices.push_back(MyCompiler::readFace(splitLine[1], normals, texCoord, points));
			vertices.push_back(MyCompiler::readFace(splitLine[2], normals, texCoord, points));
			vertices.push_back(MyCompiler::readFace(splitLine[3], normals, texCoord, points));
			if (splitLine.size() == 5)
			{

				//triangle 2
				vertices.push_back(MyCompiler::readFace(splitLine[1], normals, texCoord, points));
				vertices.push_back(MyCompiler::readFace(splitLine[3], normals, texCoord, points));
				vertices.push_back(MyCompiler::readFace(splitLine[4], normals, texCoord, points));
			}
		}
	}
}



std::vector<TransformMesh> Model::getTransforms(const char* sourceFile)
{
	std::vector<TransformMesh> transforms;
	//check if file is valid
	std::ifstream file(sourceFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << sourceFile << std::endl;
		return transforms;
	}

	TransformMesh currentTransform;

	std::string substring;
	while (MyCompiler::search(file, file.tellg(), '\"', '\"', substring))
	{
		if (substring == "name")
		{
			transforms.push_back(currentTransform);
			currentTransform = TransformMesh();
			MyCompiler::search(file, file.tellg(), '\"', '\"', currentTransform.name);
		}
		if (substring == "position")
		{
			std::string positionStr;
			MyCompiler::search(file, file.tellg(), '[', ']', positionStr);
			std::vector<std::string> splitPosition = MyCompiler::splitLine(positionStr, ",");
			currentTransform.position.x = std::stof(splitPosition[0]);
			currentTransform.position.z = -std::stof(splitPosition[1]);
			currentTransform.position.y = std::stof(splitPosition[2]);
		}
		if (substring == "scale")
		{
			std::string scaleStr;
			MyCompiler::search(file, file.tellg(), '[', ']', scaleStr);
			std::vector<std::string> splitScale = MyCompiler::splitLine(scaleStr, ",");
			currentTransform.scale.x = std::stof(splitScale[0]);
			currentTransform.scale.z = std::stof(splitScale[1]);
			currentTransform.scale.y = std::stof(splitScale[2]);
		}
		if (substring == "rotation")
		{
			std::string rotationStr;
			MyCompiler::search(file, file.tellg(), '[', ']', rotationStr);
			std::vector<std::string> splitRotation = MyCompiler::splitLine(rotationStr, ",");
			currentTransform.rotation.x = std::stof(splitRotation[0]);
			currentTransform.rotation.y = std::stof(splitRotation[1]);
			currentTransform.rotation.w = -std::stof(splitRotation[2]);
			currentTransform.rotation.z = std::stof(splitRotation[3]);
		}
		substring.clear();

	}
	//add last transform
	transforms.push_back(currentTransform);

	//remove first transform
	transforms.erase(transforms.begin());

	return transforms;
}

std::vector<Material> Model::getMaterials(const char* sourceFile)
{
	std::vector<Material> materials;

	//check if file is valid
	std::ifstream file(sourceFile);
	if (!file.is_open())
	{
		std::cerr << "ERROR: Could not open " << sourceFile << std::endl;
		return materials;
	}

	//go through line by line and generate materials
	Material currentMaterial;
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		if (splitLine[0] == "newmtl")
		{
			//add material
			materials.push_back(currentMaterial);
			currentMaterial = Material();
			currentMaterial.name = splitLine[1];
		}
		if (splitLine[0] == "map_Kd")
		{
			splitLine = MyCompiler::splitLine(splitLine.back(), "/");
			currentMaterial.textureName = "Textures/" + splitLine.back();

		}
	}

	//remove first material and add last
	materials.erase(materials.begin());
	materials.push_back(currentMaterial);

	return materials;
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