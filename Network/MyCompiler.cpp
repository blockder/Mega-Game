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

bool MyCompiler::search(std::ifstream& file, std::string word)
{
	bool foundWord = false;
	char c;
	int i = 0;
	std::streampos start_word_pos;
	while (!foundWord && file.get(c))
	{
		if (c == word[i])
		{
			if(i == 0)
				start_word_pos = file.tellg();
			i++;
		}
		else if(i > 0)
		{
			i = 0;
			file.seekg(start_word_pos);
		}

		if (i == word.size())
			foundWord = true;
	}
	return foundWord;
}

std::vector<std::string> MyCompiler::splitLine(std::string line, std::string delimiter, int minWordSize)
{
	std::vector<std::string> words;
	while (line.find(delimiter, minWordSize) != std::string::npos)
	{
		int pos = line.find(delimiter, minWordSize);
		if (pos > 0)
			words.push_back(line.substr(0, pos));
		line.erase(0, pos + delimiter.size());
		
	}

	//add last word
	words.push_back(line);
	return words;
}