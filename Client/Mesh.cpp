#include "Mesh.h"
#include<glm/gtc/type_ptr.hpp>
#define STB_IMAGE_IMPLEMENTATION
#include"stb/stb_image.h"
#include"EngineMath.h"


Mesh::Mesh(const char* texture)
{
	center = glm::vec3(0);
	scale = glm::vec3(1);

	//create VAO, and VBO
	glCreateVertexArrays(1, &VAO);
	glCreateBuffers(1, &VBO);

	//connect VBO to VAO
	glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex)); //connects VBO to buffer-slot 0 in VAO

	//set layouts
	glEnableVertexArrayAttrib(VAO, 0);													//positions
	glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, (GLuint)0);

	glEnableVertexArrayAttrib(VAO, 1);													//normals
	glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, (GLuint)3 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 2);													//colors
	glVertexArrayAttribFormat(VAO, 2, 3, GL_FLOAT, GL_FALSE, (GLuint)6 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 3);													//texCoord
	glVertexArrayAttribFormat(VAO, 3, 2, GL_FLOAT, GL_FALSE, (GLuint)9 * sizeof(float));

	//assign layouts to buffer 0 
	glVertexArrayAttribBinding(VAO, 0, 0);
	glVertexArrayAttribBinding(VAO, 1, 0);
	glVertexArrayAttribBinding(VAO, 2, 0);
	glVertexArrayAttribBinding(VAO, 3, 0);

	//create texture
	this->Texture = loadTexture(texture);
}

Mesh::Mesh(GLuint texture)
{
	center = glm::vec3(0);
	scale = glm::vec3(1);

	//create VAO, and VBO
	glCreateVertexArrays(1, &VAO);
	glCreateBuffers(1, &VBO);

	//connect VBO to VAO
	glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex)); //connects VBO to buffer-slot 0 in VAO

	//set layouts
	glEnableVertexArrayAttrib(VAO, 0);													//positions
	glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, (GLuint)0);

	glEnableVertexArrayAttrib(VAO, 1);													//normals
	glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, (GLuint)3 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 2);													//colors
	glVertexArrayAttribFormat(VAO, 2, 3, GL_FLOAT, GL_FALSE, (GLuint)6 * sizeof(float));

	glEnableVertexArrayAttrib(VAO, 3);													//texCoord
	glVertexArrayAttribFormat(VAO, 3, 2, GL_FLOAT, GL_FALSE, (GLuint)9 * sizeof(float));

	//assign layouts to buffer 0 
	glVertexArrayAttribBinding(VAO, 0, 0);
	glVertexArrayAttribBinding(VAO, 1, 0);
	glVertexArrayAttribBinding(VAO, 2, 0);
	glVertexArrayAttribBinding(VAO, 3, 0);

	this->Texture = texture;
}




void Mesh::draw(Shader& shaderProgram)
{
	shaderProgram.Active();

	//bind VAO and texture
	glBindVertexArray(VAO);
	int textureUnit = 0;
	glBindTextureUnit(textureUnit, Texture);

	//send texture to shader
	glUniform1i(glGetUniformLocation(shaderProgram.id, "texUnit"), textureUnit);

	//send opacity to shader
	glUniform1f(glGetUniformLocation(shaderProgram.id, "opacity"), opacity);

	//send movement to shader
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "movement"), 1, GL_FALSE, glm::value_ptr(glm::translate(glm::mat4(1.0f), center)));

	//send rotation to shader
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "rotation"), 1, GL_FALSE, glm::value_ptr(rotation.getMatrix()));

	//send scale to shader
	glUniformMatrix4fv(glGetUniformLocation(shaderProgram.id, "scale"), 1, GL_FALSE, glm::value_ptr(glm::scale(glm::mat4(1), scale)));

	//draw call
	glDrawArrays(GL_TRIANGLES, 0, vertices.size());

	//unbind VAO and texture
	glBindVertexArray(0);
	glBindTextureUnit(textureUnit, 0);
}

void Mesh::loadVBO()
{
	//put data in VBO 
	glNamedBufferData(VBO, sizeof(Vertex) * vertices.size(), vertices.data(), GL_DYNAMIC_DRAW);
}

GLuint Mesh::loadTexture(const char* file)
{
	//load bytes form file
	int width, height, numColch;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* bytes = stbi_load(file, &width, &height, &numColch, 0);
	if (!bytes)
		throw std::runtime_error("Failed to load texture");

	//create texture
	GLuint Texture;
	glCreateTextures(GL_TEXTURE_2D, 1, &Texture);

	//set parameters
	glTextureParameteri(Texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTextureParameteri(Texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTextureParameteri(Texture, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTextureParameteri(Texture, GL_TEXTURE_WRAP_T, GL_REPEAT);

	//put image into texture object
	int mipmapLevel = 1;
	if (numColch == 4)
	{
		glTextureStorage2D(Texture, mipmapLevel, GL_RGBA8, width, height);
		glTextureSubImage2D(Texture, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
	}
	else if (numColch == 3)
	{
		glTextureStorage2D(Texture, mipmapLevel, GL_RGB8, width, height);
		glTextureSubImage2D(Texture, 0, 0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, bytes);
	}
	else if (numColch == 2)
	{
		glTextureStorage2D(Texture, mipmapLevel, GL_RG8, width, height);
		glTextureSubImage2D(Texture, 0, 0, 0, width, height, GL_RG, GL_UNSIGNED_BYTE, bytes);
	}
	else if (numColch == 1)
	{
		glTextureStorage2D(Texture, mipmapLevel, GL_R8, width, height);
		glTextureSubImage2D(Texture, 0, 0, 0, width, height, GL_RED, GL_UNSIGNED_BYTE, bytes);
	}
	else throw std::invalid_argument("automatic texture type recognition falied");

	glGenerateTextureMipmap(Texture);

	stbi_image_free(bytes);

	return Texture;
}

void Mesh::setTexture(GLuint textureId)
{
	Texture = textureId;
}
GLuint Mesh::getTexture()
{
	return Texture;
}
glm::vec3 Mesh::worldSpace(glm::vec3 point)
{
	return rotation.rotate(scale * point) + center;
}

void Mesh::setColor(glm::vec3 color)
{
	for (Vertex& vertex : vertices)
	{
		vertex.color = color;
	}
	loadVBO();
}

glm::vec3 Mesh::getColor()
{
	return vertices[0].color;
}

void Mesh::setOpacity(float opacity)
{
	this->opacity = opacity;
}
void Mesh::setUVScale(float width, float height)
{
	for (Vertex& vertex : vertices)
	{
		vertex.texCoord.x -= 0.5;
		vertex.texCoord.x *= width;
		vertex.texCoord.x += 0.5;

		vertex.texCoord.y -= 0.5;
		vertex.texCoord.y *= height;
		vertex.texCoord.y += 0.5;
	}
	loadVBO();
}

float Mesh::getRadious()
{
	float radious = 0;
	for (glm::vec3& point : points)
	{
		radious = glm::max(radious, glm::length(point * scale));
	}
	return radious;
}

bool Mesh::touchRay(glm::vec3 loc, glm::vec3 ray, glm::vec3& hit)
{
	float minDistance = glm::distance(loc, center) + getRadious() + 9999;
	bool touch = false;
	for (int i = 0; i < vertices.size() / 3; i++)
	{
		glm::vec3 t1 = worldSpace(vertices[i * 3].pos);
		glm::vec3 t2 = worldSpace(vertices[i * 3 + 1].pos);
		glm::vec3 t3 = worldSpace(vertices[i * 3 + 2].pos);

		glm::vec3 currentHit;
		if (Math::interTriangle(t1, t2, t3, loc, ray, currentHit))
		{
			float distance = glm::distance(loc, currentHit);
			if (distance < minDistance && glm::dot(currentHit - loc, ray) > 0)
			{
				touch = true;
				minDistance = distance;
				hit = currentHit;
			}
		}
	}
	return touch;
}

glm::vec3 Mesh::getNormal(int vertex)
{
	glm::vec3 normal = vertices[vertex].normal;
	normal /= scale;
	normal = rotation.rotate(normal);
	normal = glm::normalize(normal);
	return normal;
}
