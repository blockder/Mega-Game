#include"MyCompiler.h"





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
		if (pos > 0)
			words.push_back(line.substr(0, pos));
		line.erase(0, pos + delimiter.size());
		
	}

	//add last word
	words.push_back(line);
	return words;
}