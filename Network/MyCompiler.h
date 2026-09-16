#pragma once
#include<string>
#include<sstream>
#include<fstream>
#include<iostream>
#include <ios>
#include<glm/glm.hpp>
#include<vector>

class MyCompiler
{
public:
	static std::vector<std::string> splitLine(std::string line, std::string delimiter);
	
	static bool search(std::ifstream& file, std::streampos startPos, char start, char end, std::string& result);

	static bool search(std::ifstream& file, std::string word);
	
	
};