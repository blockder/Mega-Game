#include"MyCompiler.h"





bool MyCompiler::search(std::ifstream& file,  char start, char end, std::string& result)
{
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

bool MyCompiler::search(std::ifstream& file, std::string word, std::streampos startSearch, std::streamoff length)
{
	bool foundWord = false;
	char c;
	size_t i = 0;
	std::streampos start_word_pos;
	std::streampos endSearch = startSearch + length;
	file.seekg(startSearch);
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

		//foudn word
		if (i == word.size())
			foundWord = true;

		//reach end
		if (length >= 0 && file.tellg() > endSearch)
			break;
	}
	return foundWord;
}



bool MyCompiler::searchOutside(std::ifstream& file, std::string word, std::streampos startPos, std::streamoff length)
{
	file.seekg(startPos);
	std::streampos endPos = startPos + length;
	int closeToFind = 0;
	int match = 0;
	std::streampos startWord;
	char c;
	while (file.get(c))
	{
		//update closeToFind
		if (c == '{' || c == '[' || c == '(')
			closeToFind++;
		else if (closeToFind > 0 && (c == '}' || c == ']' || c == ')'))
		{
			closeToFind--;
			match = 0;
		}

		//outisde { }
		if (closeToFind == 0)
		{
			if (c == word[match])
			{
				if (match == 0)
					startWord = file.tellg();
				match++;
			}
			else if (match > 0)
			{
				match = 0;
				file.seekg(startWord);
			}
		}

		//successfull match
		if (match == word.length())
			return true;

		//reach end
		if (length >= 0 && file.tellg() > endPos)
			break;
	}
	return false;
}

std::string MyCompiler::coppy(std::ifstream& file, std::streampos start, std::streampos end)
{
	std::streampos currentPos = file.tellg();
	file.seekg(start);
	std::streamoff count = end - start + 1;
	char* data = new char[count];
	file.read(data, count);
	std::string result(data, count);
	delete[] data;
	file.seekg(currentPos);
	return result;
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
// **JSON **
JSON::Value::Value(std::ifstream& file, std::streampos startPos, std::streamoff length)
{
	std::streampos startItem = startPos;
	MyCompiler::searchOutside(file, ",", startItem, length);
	std::streampos endJump = file.tellg();
	std::streampos endItem = endJump - std::streamoff(2);


	//search value
	//if has block
	if (MyCompiler::search(file, "{", startItem, endItem - startItem))
	{
		Block(file, startItem);
	}
	else
	{
		value = MyCompiler::coppy(file, startItem, endItem);
	}

	//go to end of item
	file.seekg(endJump);
}

JSON::Item::Item(std::ifstream& file, std::streampos startPos, std::streamoff length)
{
	file.seekg(startPos);

	//get name
	MyCompiler::search(file, '\"', '\"', name);
	MyCompiler::search(file, ":", startPos, length);

	
	//find start & end of item
	std::streampos startItem = file.tellg();
	length -= startItem - startPos;
	MyCompiler::searchOutside(file, ",", startItem, length);
	std::streampos endJump = file.tellg();
	std::streampos endItem = endJump - std::streamoff(1);
	
	//get inside [ ]
	if (MyCompiler::searchOutside(file, "]", startItem, endItem - startItem))
	{
		endItem = file.tellg() - std::streamoff(1);
		MyCompiler::search(file, "[", startItem, length);
		startItem = file.tellg();
	}

	//get values inside item
	file.seekg(startItem);
	std::streamoff left_to_read = endItem - startItem;
	while (left_to_read > 0)
	{
		Value value(file, file.tellg(), left_to_read);
		values.push_back(value);
		left_to_read = endItem - file.tellg();
	}

	//go to end of item
	file.seekg(endJump);

}

void JSON::Value::Block(std::ifstream& file, std::streampos startPos)
{
	//find start & end
	MyCompiler::search(file, "{", startPos);
	std::streampos start = file.tellg() + std::streamoff(-1);
	MyCompiler::searchOutside(file, "}", startPos);
	std::streampos end = file.tellg() + std::streamoff(-1);

	//get items inside block
	file.seekg(start);
	std::streamoff left_to_read = end - start;
	while (left_to_read > 0)
	{
		Item item(file, file.tellg(), left_to_read);
		items.push_back(item);
		left_to_read = end - file.tellg();
	}

	//go to end of block
	file.seekg(end + std::streamoff(1));
}

JSON::Item& JSON::Value::operator[](std::string name)
{
	for (int i = 0; i < items.size(); i++)
	{
		if (items[i].name == name)
			return items[i];
	}
	Item garbage;
	return garbage;
}
bool JSON::Value::getItem(std::string name, JSON::Item& item)
{
	for (int i = 0; i < items.size(); i++)
	{
		if (items[i].name == name)
		{
			item = items[i];
			return true;
		}
	}
	return false;
}
JSON::Value JSON::compile(const char* filePath)
{
	//open file
	std::ifstream file;
	file.open(filePath, std::ios::in | std::ios::binary);

	if (!file.is_open())
		std::cout << "couldn't open " << filePath << std::endl;

	//find start & end
	std::streampos end = file.seekg(0, std::ios::end).tellg();
	std::streampos start = file.seekg(0, std::ios::beg).tellg();
	std::streamoff fileSize = end - start - 1;
	JSON::Value value(file, start, fileSize);

	file.close();
	return value;
}
