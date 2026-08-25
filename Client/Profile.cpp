#include"Profile.h"

Profile::Profile(std::string username, std::string baseName, std::string gunName, glm::vec3 tankColor)
{
	this->username = username;
	this->baseName = baseName;
	this->gunName = gunName;
	this->tankColor = tankColor;
}