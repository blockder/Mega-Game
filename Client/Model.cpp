#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include"Model.h"
#include"Camera.h"
#include"MyCompiler.h"



Model::Model(const char* name, const char* file, const char* texture) : Mesh(texture)
{
	this->name = name;
	this->textureName = texture;
	loadModel(file);

	loadVBO();
}
Model::Model(const char* texture) : Mesh(texture)
{
	this->textureName = texture;
}
Model::Model(const Model& other) : Mesh(other.textureName.c_str())
{
	this->name = other.name;
	this->textureName = other.textureName;
	this->center = other.center;
	this->rotation = other.rotation;
	this->scale = other.scale;
	this->vertices = other.vertices;
	this->points = other.points;
	this->color = other.color;
	loadVBO();
}

std::vector<Model> Model::loadModels(const char* sourceFile, const char* transformFile,  const char* materialFile)
{
	std::vector<Model> models = loadModels(sourceFile, materialFile);

	//get transform
	std::vector<TransformMesh> transforms = getTransforms(transformFile);

	for (Model& model : models)
	{
		//set transform
		for (TransformMesh& t : transforms)
		{
			if (t.name == model.name)
			{
				model.center = t.position;
				model.rotation = Quaternion(t.rotation.x, t.rotation.y, t.rotation.z, t.rotation.w);
				model.scale = t.scale;
				break;
			}
		}
	}
	return models;
}
std::vector<Model> Model::loadModels(const char* sourceFile, const char* materialsFile)
{
	std::vector<Model> models;

	//get mateials
	std::vector<Material> materials = getMaterials(materialsFile);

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

	Model currentModel("Textures/blank.png");
	std::string line;
	while (std::getline(file, line))
	{
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
		{
			glm::vec3 point(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3]));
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
			currentModel.vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
			currentModel.vertices.push_back(readFace(splitLine[2], normals, texCoord, points));
			currentModel.vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
			if (splitLine.size() == 5)
			{

				//triangle 2
				currentModel.vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
				currentModel.vertices.push_back(readFace(splitLine[4], normals, texCoord, points));
			}
		}

		//insert model
		if (firstWord == "o")
		{
			currentModel.loadVBO();
			models.push_back(currentModel);
			currentModel = Model("Textures/blank.png");
			currentModel.name = splitLine[1];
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
			currentModel.textureName = mat.textureName;
			currentModel.setTexture(Mesh::loadTexture(mat.textureName.c_str()));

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
		std::vector<std::string> splitLine = MyCompiler::splitLine(line, " ");
		std::string firstWord = splitLine[0];

		//fill points, texCoord and normals
		if (firstWord == "v")
		{
			points.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));
		}
		if (firstWord == "vt")
			texCoord.push_back(glm::vec2(std::stof(splitLine[1]), std::stof(splitLine[2])));
		if (firstWord == "vn")
			normals.push_back(glm::vec3(std::stof(splitLine[1]), std::stof(splitLine[2]), std::stof(splitLine[3])));

		//build vertices
		if (firstWord == "f")
		{
			//triangle 1
			vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
			vertices.push_back(readFace(splitLine[2], normals, texCoord, points));
			vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
			if (splitLine.size() == 5)
			{

				//triangle 2
				vertices.push_back(readFace(splitLine[1], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[3], normals, texCoord, points));
				vertices.push_back(readFace(splitLine[4], normals, texCoord, points));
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


Vertex Model::readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points)
{
	std::vector<std::string> v_vt_vn = MyCompiler::splitLine(face, "/");
	glm::vec3 v = points[std::stoi(v_vt_vn[0]) - 1];
	glm::vec2 vt = texCoord[std::stoi(v_vt_vn[1]) - 1];
	glm::vec3 vn = normals[std::stoi(v_vt_vn[2]) - 1];
	return Vertex(v, vn, vt);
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

void Model::drawOutline(Shader& effect3d, Camera& camera, glm::vec3 color, float thickness, bool depthTest)
{
	glStencilMask(0x00);
	glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
	if(!depthTest)
		glDisable(GL_DEPTH_TEST);

	//modifications before draw
	glm::vec3 originalColor = getColor();
	glm::vec3 originalScale = scale;
	scale *= thickness;
	setColor(color);

	//draw call
	draw(effect3d, camera);

	
	setColor(originalColor);
	scale = originalScale;

	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glStencilMask(0xFF);
	glEnable(GL_DEPTH_TEST);
}

