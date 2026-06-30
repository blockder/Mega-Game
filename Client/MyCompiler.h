#pragma once
#include<string>
#include<sstream>
#include<fstream>
#include<iostream>
#include <ios>
#include"Vertex.h"
#include<glm/glm.hpp>
#include<vector>

class MyCompiler
{
public:
	static std::vector<std::string> splitLine(std::string line, std::string delimiter);
	static Vertex readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points);
	static bool search(std::ifstream& file, std::streampos startPos, char start, char end, std::string& result);
	
	
};