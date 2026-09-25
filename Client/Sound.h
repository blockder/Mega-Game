#pragma once
#include<openAL/al.h>
#include<openAL/alc.h>
#include<string>
#include<glm/glm.hpp>
#include<vector>
#include"MyCompiler.h"


class Sound
{
public:

	glm::vec3 position;
	float volume;


	Sound() = default;
	Sound(const char* file, int numBuffers, unsigned int maxBufferSize = 0);
	Sound(const Sound& other);
	

	void stream();
	void play();
	void pause();
	void stop();
	void setPos(glm::vec3 pos);
	void setVolume(float volume);
	bool isPlaying();
	bool isStreaming();


private:
	std::string soundName;
	WAVFile fileData;
	unsigned int maxBufferSize;
	bool readyToStream;

	//openAL 
	ALuint source;
	std::vector<ALuint> buffers;


	static WAVFile loadWavFile(const char* file);
	void loadBuffer(std::ifstream& in_stream, ALuint buffer);
	void fillAllBuffers();
	void streamLoader();
};