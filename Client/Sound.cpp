#include"Sound.h"
#include<iostream>
#include<fstream>
#include"MyCompiler.h"

Sound::Sound(const char* file)
{
	this->soundName = file;
	this->position = glm::vec3(0);
	this->volume = 1.0f;

	//generate source
	alGenSources(1, &source);

	//generate buffer
	alGenBuffers(1, &buffer);

	//load wav file
	loadWavFile(file, buffer);

	//attach buffer to source
	alSourcei(source, AL_BUFFER, buffer);

	//set reference distance
	alSourcef(source, AL_REFERENCE_DISTANCE, 30.0f);
	
	
}

Sound::Sound(const Sound& other) : Sound(other.soundName.c_str())
{
	setVolume(other.volume);
	setPos(other.position);
}

void Sound::setPos(glm::vec3 pos)
{
	this->position = pos;
	alSource3f(source, AL_POSITION, pos.x, pos.y, pos.z);

}





void Sound::setVolume(float volume)
{
	this->volume = volume;
	alSourcef(source, AL_GAIN, volume);
	
}

bool Sound::isPlaying()
{
	ALint state;
	alGetSourcei(source, AL_SOURCE_STATE, &state);
	return state == AL_PLAYING;
}



void Sound::play()
{
	alSourcePlay(source);
}

void Sound::pause()
{
	alSourcePause(source);
}

void Sound::stop()
{
	alSourceStop(source);
}



void Sound::loadWavFile(const char* file, ALuint buffer)
{
	std::ifstream in_stream;
	in_stream.open(file, std::ios::in | std::ios::binary);

	//check if file is open
	if (!in_stream.is_open())
		std::cout << "couldn't open " << file << std::endl;

	uint8_t bytes[4];

	if (!MyCompiler::search(in_stream, "RIFF"))
		std::cout << "didn't find RIFF" << std::endl;
	

	//skip
	in_stream.seekg(sizeof(uint32_t), std::ios::cur);

	if (!MyCompiler::search(in_stream, "WAVE"))
		std::cout << "didn't find WAVE" << std::endl;
		

	if (!MyCompiler::search(in_stream, "fmt"))
		std::cout << "didn't find fmt" << std::endl;

	//skip
	in_stream.seekg(sizeof(uint8_t), std::ios::cur);
	in_stream.seekg(sizeof(uint32_t), std::ios::cur);
	in_stream.seekg(sizeof(uint16_t), std::ios::cur);

	//read numfer of channels
	uint16_t num_channels;
	in_stream.read((char*) & num_channels, sizeof(uint16_t));

	//read ample rate
	uint32_t sample_rate;
	in_stream.read((char*) &sample_rate, sizeof(uint32_t));

	//skip
	in_stream.seekg(sizeof(uint32_t), std::ios::cur);
	in_stream.seekg(sizeof(uint16_t), std::ios::cur);

	//read bits per sample
	uint16_t bits_per_sample;
	in_stream.read((char*) &bits_per_sample, sizeof(uint16_t));

	
	if (!MyCompiler::search(in_stream, "data"))
		std::cout << "didn't find data" << std::endl;

	//read data size
	uint32_t dataSize;
	in_stream.read((char*) &dataSize, sizeof(uint32_t));

	//read actuall data
	uint8_t* data = new uint8_t[dataSize];
	in_stream.read((char*)data, sizeof(uint8_t) * dataSize);

	//close stream
	in_stream.close();

	//format
	ALenum format;
	if (num_channels == 1 && bits_per_sample == 8)
		format = AL_FORMAT_MONO8;
	else if (num_channels == 1 && bits_per_sample == 16)
		format = AL_FORMAT_MONO16;
	else if (num_channels == 2 && bits_per_sample == 8)
		format = AL_FORMAT_STEREO8;
	else if (num_channels == 2 && bits_per_sample == 16)
		format = AL_FORMAT_STEREO16;
	else
		std::cout << "unknows format type" << std::endl;

	//insert data into buffer
	alBufferData(buffer, format, data, dataSize, sample_rate);

	//free data memory
	delete[] data;
}
