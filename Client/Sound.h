#pragma once
#include<openAL/al.h>
#include<openAL/alc.h>
#include<string>
#include<glm/glm.hpp>

class Sound
{
public:

	glm::vec3 position;
	float volume;

	Sound() = default;
	Sound(const char* file);
	Sound(const Sound& other);
	

	void play();
	void pause();
	void stop();
	void setPos(glm::vec3 pos);
	void setVolume(float volume);
	bool isPlaying();

private:
	std::string soundName;
	

	//openAL 
	ALuint source;
	ALuint buffer;


	static void loadWavFile(const char* file, ALuint buffer);

};