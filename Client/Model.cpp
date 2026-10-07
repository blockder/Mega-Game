#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include"Model.h"
#include"Camera.h"
#include"MyCompiler.h"



Model::Model(const char* name, const char* file, const char* texture) : Mesh(texture)
{
	this->name = name;
	loadModel(file);

	loadVBO();
}
Model::Model(const char* gltf, const char* bin)
{
	*this = load_glTF(gltf, bin)[0];
}
Model::Model(const char* texture) : Mesh(texture)
{
	
}
Model::Model(std::string name, GLuint texture,
	std::vector<glm::vec3>& points, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoords, std::vector<uint16_t>& indices) : Mesh(texture)
{
	this->name = name;
	this->points = points;

	//make vertices
	for (int i = 0; i < indices.size(); i++)
	{
		vertices.push_back(Vertex(points[indices[i]], normals[indices[i]], texCoords[indices[i]]));
	}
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
			currentModel.setTexture(mat.textureId);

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
	while (MyCompiler::search(file, '\"', '\"', substring))
	{
		if (substring == "name")
		{
			transforms.push_back(currentTransform);
			currentTransform = TransformMesh();
			MyCompiler::search(file, '\"', '\"', currentTransform.name);
		}
		if (substring == "position")
		{
			std::string positionStr;
			MyCompiler::search(file, '[', ']', positionStr);
			std::vector<std::string> splitPosition = MyCompiler::splitLine(positionStr, ",");
			currentTransform.position.x = std::stof(splitPosition[0]);
			currentTransform.position.z = -std::stof(splitPosition[1]);
			currentTransform.position.y = std::stof(splitPosition[2]);
		}
		if (substring == "scale")
		{
			std::string scaleStr;
			MyCompiler::search(file, '[', ']', scaleStr);
			std::vector<std::string> splitScale = MyCompiler::splitLine(scaleStr, ",");
			currentTransform.scale.x = std::abs(std::stof(splitScale[0]));
			currentTransform.scale.z = std::abs(std::stof(splitScale[1]));
			currentTransform.scale.y = std::abs(std::stof(splitScale[2]));
		}
		if (substring == "rotation")
		{
			std::string rotationStr;
			MyCompiler::search(file, '[', ']', rotationStr);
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
			currentMaterial.textureId = Mesh::loadTexture(currentMaterial.textureName.c_str());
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
	glm::vec3 originalColor = this->color;
	glm::vec3 originalScale = scale;
	scale *= thickness;
	this->color = color;

	//draw call
	draw(effect3d, camera);

	
	this->color = originalColor;
	scale = originalScale;

	glStencilFunc(GL_ALWAYS, 1, 0xFF);
	glStencilMask(0xFF);
	glEnable(GL_DEPTH_TEST);
}

std::vector<Model> Model::load_glTF(const char* file, const char* binFile)
{
	std::vector<Model> models;
	JSON::Value value = JSON::compile(file);

	//load materials
	std::vector<Material> materials = loadMaterials(value);

	//open bin
	std::ifstream bin;
	bin.open(binFile, std::ios::in | std::ios::binary);
	if (!bin.is_open())
		std::cout << "couldn't open bin:" << binFile << std::endl;


	//for each mesh
	JSON::Item& meshes = value["meshes"];
	for (int i = 0; i < meshes.values.size(); i++)
	{
		JSON::Value& mesh = meshes.values[i];
		std::string name = mesh["name"].values[0].value;

		//extract accessors
		JSON::Value& primitives = mesh["primitives"].values[0];
		JSON::Value& attributes = primitives["attributes"].values[0];
		int positionAccessor = std::stoi(attributes["POSITION"].values[0].value);
		int normalAccessor = std::stoi(attributes["NORMAL"].values[0].value);
		int texCoordAccessor = std::stoi(attributes["TEXCOORD_0"].values[0].value);
		int indicesAccessor = std::stoi(primitives["indices"].values[0].value);
		int materialID = std::stoi(primitives["material"].values[0].value);

		//get texture id
		GLuint textureId = materials[materialID].textureId;

		//attributes 
		std::vector<glm::vec3> points = readAccessor<glm::vec3>(value, bin, positionAccessor);
		std::vector<glm::vec3> normals = readAccessor<glm::vec3>(value, bin, normalAccessor);
		std::vector<glm::vec2> texCoords = readAccessor<glm::vec2>(value, bin, texCoordAccessor);
		std::vector<uint16_t> indices = readAccessor<uint16_t>(value, bin, indicesAccessor);

		//create mesh
		models.push_back(Model(name, textureId, points, normals, texCoords, indices));
	}

	//close bin
	bin.close();

	transformModels(value, models);
	return models;
}

template<typename T>
std::vector<T> Model::readAccessor(JSON::Value& value, std::ifstream& bin, int accessorId)
{
	//read accessor
	JSON::Item& accessors = value["accessors"];
	JSON::Value& accessor = accessors.values[accessorId];
	int count = std::stoi(accessor["count"].values[0].value);
	int bufferviewId = std::stoi(accessor["bufferView"].values[0].value);

	//read bufferview
	JSON::Item& bufferViews = value["bufferViews"];
	JSON::Value& bufferView = bufferViews.values[bufferviewId];
	int buffer = std::stoi(bufferView["buffer"].values[0].value);
	int byteOffset = std::stoi(bufferView["byteOffset"].values[0].value);

	//read from buffer
	std::vector<T> array(count);
	size_t length = sizeof(T) * count;
	bin.seekg(byteOffset);
	bin.read((char*)array.data(), length);
	return array;

}

void Model::transformModels(JSON::Value& value, std::vector<Model>& models)
{
	JSON::Item& nodes = value["nodes"];
	for (int i = 0; i < nodes.values.size(); i++)
	{
		JSON::Value& node = nodes.values[i];
		int meshId = std::stoi(node["mesh"].values[0].value);
		if (meshId >= models.size())
			continue;

		//translation
		JSON::Item translation;
		if (node.getItem("translation", translation))
		{
			float x = std::stof(translation.values[0].value);
			float y = std::stof(translation.values[1].value);
			float z = std::stof(translation.values[2].value);
			models[meshId].center = glm::vec3(x, y, z);
		}

		//rotation
		JSON::Item rotation;
		if (node.getItem("rotation", rotation))
		{
			float i = std::stof(rotation.values[0].value);
			float j = std::stof(rotation.values[1].value);
			float k = std::stof(rotation.values[2].value);
			float w = std::stof(rotation.values[3].value);
			models[meshId].rotation = Quaternion(w, i, j, k);
		}

		//scale
		JSON::Item scale;
		if (node.getItem("scale", scale))
		{
			float x = std::abs(std::stof(scale.values[0].value));
			float y = std::abs(std::stof(scale.values[1].value));
			float z = std::abs(std::stof(scale.values[2].value));
			models[meshId].scale = glm::vec3(x, y, z);
		}
	}
	
}

std::vector<Material> Model::loadMaterials(JSON::Value& value)
{
	 std::vector<Material> materialList;
	 JSON::Item& materials = value["materials"];
	 for (int i = 0; i < materials.values.size(); i++)
	 {
		 JSON::Value& material = materials.values[i];
		 Material mat;
		 mat.name = material["name"].values[0].value;

		 //find texture name
		 JSON::Value pbrMetallicRoughness = material["pbrMetallicRoughness"].values[0];
		 JSON::Item baseColorTexture;
		 if (pbrMetallicRoughness.getItem("baseColorTexture", baseColorTexture))
		 {
			 int textureIndex = std::stoi(baseColorTexture.values[0]["index"].values[0].value);
			 int imageIndex = std::stoi(value["textures"].values[textureIndex]["source"].values[0].value);
			 std::string uri = value["images"].values[imageIndex]["uri"].values[0].value;
			 size_t start = uri.find('\"', 0) + 1;
			 size_t end = uri.find('\"', start);
			 uri = uri.substr(start, end - start);
			 mat.textureName = "Textures/" + uri;
		 }
		 else
			 mat.textureName = "Textures/blank.png";
		 mat.textureId = Mesh::loadTexture(mat.textureName.c_str());
		 materialList.push_back(mat);
	 }
	 return materialList;
}
