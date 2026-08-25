#pragma once
#include<string>
#include<glm/glm.hpp>

class Profile
{
public:
	std::string username;
	std::string baseName;
	std::string gunName;
	glm::vec3 tankColor;

	Profile() = default;
	Profile(std::string username, std::string baseName, std::string gunName, glm::vec3 tankColor);
};