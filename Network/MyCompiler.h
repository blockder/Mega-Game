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
	static std::vector<std::string> splitLine(std::string line, std::string delimiter, int minWordSize = 0);
	
	static bool search(std::ifstream& file, char start, char end, std::string& result);
	static bool search(std::ifstream& file, std::string word, std::streampos startPos, std::streamoff length = -1);
	static bool searchOutside(std::ifstream& file, std::string word, std::streampos startPos, std::streamoff length = -1);
	static std::string coppy(std::ifstream& file, std::streampos start, std::streampos end);
	
};

struct WAVFile
{
	uint16_t num_channels;
	uint32_t sample_rate;
	uint16_t bits_per_sample;
	uint32_t data_size;
	int format;

	WAVFile() = default;
	WAVFile(uint16_t num_channels, uint32_t sample_rate, uint16_t bits_per_sample, uint32_t data_size, int format)
		:num_channels(num_channels), sample_rate(sample_rate), bits_per_sample(bits_per_sample), data_size(data_size), format(format) {
	}

};

namespace JSON
{
	
	class Item;

	
	class Value
	{
	public:
		std::vector<Item> items;
		std::string value;

		Value() = default;
		Value(std::ifstream& file, std::streampos startPos, std::streamoff length);

		void Block(std::ifstream& file, std::streampos startPos);
		Item& operator[](std::string name);
		bool getItem(std::string name, Item& item);
	};

	class Item
	{
	public:
		std::string name;
		std::vector<Value> values;

		Item() = default;
		Item(std::ifstream& file, std::streampos startPos, std::streamoff length);
	
	};

	Value compile(const char* filePath);


}