#include "CubeMap.h"
#include"Camera.h"

#include"stb/stb_image.h"
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include"EngineMath.h"

CubeMap::CubeMap(glm::vec3 center, float scale, const char* right, const char* left, const char* top, const char* bottom, const char* front, const char* back) : Mesh(right)
{
	this->center = center;
	this->scale = glm::vec3(scale);

	createHitBox();
	loadTexture(right, left, top, bottom, front, back);
}

void CubeMap::draw(Shader& shaderProgram, Camera& camera)
{
	shaderProgram.Active();

	//send camera matrix
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "camera"), 1, GL_FALSE, glm::value_ptr(camera.getMatrix()));

	Mesh::draw(shaderProgram);

}
void CubeMap::drawSkyBox(Shader& shaderProgram, Camera& camera)
{
	//get camera matrix
	glm::mat4 view = glm::inverse(glm::mat4(camera.rotation));
	glm::mat4 projection = glm::perspective(camera.FOV, camera.aspectRatio, camera.nearPlane, camera.farPlane);
	projection[2].z = -1;
	projection[3].z = 0;
	glm::mat4 camMatrix = projection * view;

	shaderProgram.Active();

	//send camera matrix
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "camera"), 1, GL_FALSE, glm::value_ptr(camMatrix));

	glDepthFunc(GL_LEQUAL);
	Mesh::draw(shaderProgram);
	glDepthFunc(GL_LESS);
}
void CubeMap::loadTexture(const char* right, const char* left, const char* top, const char* bottom, const char* front, const char* back)
{
	//create cube map texture
	GLuint Texture;
	glCreateTextures(GL_TEXTURE_CUBE_MAP, 1, &Texture);

	//set parameters
	glTextureParameteri(Texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTextureParameteri(Texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(Texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTextureParameteri(Texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTextureParameteri(Texture, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	//put textures into a vector
	const char* faceTextures[6] = {right, left, top, bottom, back, front};


	int mmLevels = 1;

	//set storage
	{
		int width, height, numColch;
		stbi_info(faceTextures[0], &width, &height, &numColch);
		switch (numColch)
		{
		case 4:
			glTextureStorage2D(Texture, mmLevels, GL_RGBA8, width, height);
			break;
		case 3:
			glTextureStorage2D(Texture, mmLevels, GL_RGB8, width, height);
			break;
		case 2:
			glTextureStorage2D(Texture, mmLevels, GL_RG8, width, height);
			break;
		case 1:
			glTextureStorage2D(Texture, mmLevels, GL_R8, width, height);
			break;
		}
	}
	//upload data to all sides of texture
	for (int i = 0; i < 6; i++)
	{
		//load bytes form file
		int width, height, numColch;
		stbi_set_flip_vertically_on_load(false);
		unsigned char* bytes = stbi_load(faceTextures[i], &width, &height, &numColch, 0);
		if (!bytes)
			throw std::runtime_error("Failed to load texture");


		//insert image data
		if (numColch == 4)
		{
			glTextureSubImage3D(Texture, 0, 0, 0, i, width, height, 1, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
		}
		else if (numColch == 3)
		{
			glTextureSubImage3D(Texture, 0, 0, 0, i, width, height, 1, GL_RGB, GL_UNSIGNED_BYTE, bytes);
		}
		else if (numColch == 2)
		{
			glTextureSubImage3D(Texture, 0, 0, 0, i, width, height, 1, GL_RG, GL_UNSIGNED_BYTE, bytes);
		}
		else if (numColch == 1)
		{
			glTextureSubImage3D(Texture, 0, 0, 0, i, width, height, 1, GL_RED, GL_UNSIGNED_BYTE, bytes);
		}
		else throw std::invalid_argument("automatic texture type recognition falied");

		//glGenerateTextureMipmap(Texture);

		stbi_image_free(bytes);
	}

	//set texture
	setTexture(Texture);
}
void CubeMap::createHitBox()
{
	//points
	glm::vec3 lbd(-1, -1, -1);
	glm::vec3 ltd(-1, -1, 1);
	glm::vec3 rtd(1, -1, 1);
	glm::vec3 rbd(1, -1, -1);
	glm::vec3 lbu(-1, 1, -1);
	glm::vec3 ltu(-1, 1, 1);
	glm::vec3 rtu(1, 1, 1);
	glm::vec3 rbu(1, 1, -1);
	points.push_back(lbd);
	points.push_back(ltd);
	points.push_back(rtd);
	points.push_back(rbd);
	points.push_back(lbu);
	points.push_back(ltu);
	points.push_back(rtu);
	points.push_back(rbu);

	//front
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0, -1), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, 0, -1), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 0, -1), glm::vec3(1), glm::vec2(1, 1)));

	vertices.push_back(Vertex(rbu, glm::vec3(0, 0, -1), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 0, -1), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, 0, -1), glm::vec3(1), glm::vec2(0, 0)));

	//back
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 1)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, 0, 1), glm::vec3(1), glm::vec2(1, 0)));

	//left
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(lbd, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(1, 1)));

	vertices.push_back(Vertex(lbu, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(-1, 0, 0), glm::vec3(1), glm::vec2(0, 0)));

	//right
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(0, 1)));

	vertices.push_back(Vertex(rbu, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(rtu, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(rtd, glm::vec3(1, 0, 0), glm::vec3(1), glm::vec2(1, 0)));

	//top
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rbu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(1, 1)));

	vertices.push_back(Vertex(rtu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(ltu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(lbu, glm::vec3(0, 1, 0), glm::vec3(1), glm::vec2(0, 0)));

	//buttom
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(1, 0)));
	vertices.push_back(Vertex(rbd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(0, 0)));
	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(0, 1)));

	vertices.push_back(Vertex(rtd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(0, 1)));
	vertices.push_back(Vertex(ltd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(1, 1)));
	vertices.push_back(Vertex(lbd, glm::vec3(0, -1, 0), glm::vec3(1), glm::vec2(1, 0)));

	loadVBO();
}
