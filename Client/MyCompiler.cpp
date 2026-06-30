#include"MyCompiler.h"




Vertex MyCompiler::readFace(std::string face, std::vector<glm::vec3>& normals, std::vector<glm::vec2>& texCoord, std::vector<glm::vec3>& points)
{
	std::vector<std::string> v_vt_vn = splitLine(face, "/");
	glm::vec3 v = points[std::stoi(v_vt_vn[0]) - 1];
	glm::vec2 vt = texCoord[std::stoi(v_vt_vn[1]) - 1];
	glm::vec3 vn = normals[std::stoi(v_vt_vn[2]) - 1];
	return Vertex(v, vn, glm::vec3(1), vt);
}

bool MyCompiler::search(std::ifstream& file, std::streampos startPos,  char start, char end, std::string& result)
{
	file.seekg(startPos);
	bool coppy = false;
	bool complete = false;
	char c;
	while (file.get(c) && !complete)
	{
		if (c == end && coppy)
		{
			coppy = false;
			complete = true;
			break;
		}
		if (coppy)
			result.push_back(c);
		if (c == start)
			coppy = true;
	}
	return complete;
}

std::vector<std::string> MyCompiler::splitLine(std::string line, std::string delimiter)
{
	std::vector<std::string> words;
	while (line.find(delimiter) != std::string::npos)
	{
		int pos = line.find(delimiter);
		words.push_back(line.substr(0, pos));
		line.erase(0, pos + delimiter.size());
	}

	//add last word
	words.push_back(line);
	return words;
}