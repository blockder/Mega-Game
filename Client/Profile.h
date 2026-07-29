#pragma once
#include<string>

class Profile
{
public:
	std::string username;
	std::string baseName;
	std::string gunName;

	Profile() = default;
	Profile(std::string username, std::string baseName, std::string gunName);
};