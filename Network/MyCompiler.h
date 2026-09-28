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
	
	static bool search(std::ifstream& file, std::streampos startPos, char start, char end, std::string& result);

	static bool search(std::ifstream& file, std::string word);
	
	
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