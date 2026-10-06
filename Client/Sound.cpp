#include"Sound.h"
#include<iostream>
#include<fstream>
#include<chrono>
#include<thread>

Sound::Sound(const char* file, int numBuffers, unsigned int maxBufferSize)
{
	this->soundName = file;
	this->position = glm::vec3(0);
	this->volume = 1.0f;
	this->maxBufferSize = maxBufferSize;
	readyToStream = true;

	//load wav file
	fileData = loadWavFile(file);

	//generate source
	alGenSources(1, &source);

	//set reference distance
	alSourcef(source, AL_REFERENCE_DISTANCE, 30.0f);

	//generate buffer
	buffers.resize(numBuffers);
	alGenBuffers(numBuffers, buffers.data());

	//fill buffers and attach to source
	fillAllBuffers();

}

Sound::Sound(const Sound& other)
{
	//coppy parameters
	this->volume = other.volume;
	this->position = other.position;
	this->fileData = other.fileData;
	this->soundName = other.soundName;
	this->maxBufferSize = other.maxBufferSize;
	this->readyToStream = other.readyToStream;

	//generate source
	alGenSources(1, &source);

	//set reference distance
	alSourcef(source, AL_REFERENCE_DISTANCE, 30.0f);

	//generate buffer
	buffers.resize(other.buffers.size());
	alGenBuffers(other.buffers.size(), buffers.data());

	//fill buffers and attach to source
	fillAllBuffers();

	setVolume(volume);
	setPos(position);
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

bool Sound::isStreaming()
{
	return readyToStream && !isPlaying();
}

void Sound::stream()
{
	if (isStreaming())
		return;

	readyToStream = false;
	alSourcePlay(source);
	std::thread streamThread(&Sound::streamLoader, this);
	streamThread.detach();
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



WAVFile Sound::loadWavFile(const char* file)
{
	std::ifstream in_stream;
	in_stream.open(file, std::ios::in | std::ios::binary);

	//check if file is open
	if (!in_stream.is_open())
	{
		std::cout << "couldn't open " << file << std::endl;
		return WAVFile();
	}
	

	
	if (!MyCompiler::search(in_stream, "RIFF", in_stream.tellg()))
		std::cout << "didn't find RIFF" << std::endl;
	

	//skip
	in_stream.seekg(sizeof(uint32_t), std::ios::cur);

	if (!MyCompiler::search(in_stream, "WAVE", in_stream.tellg()))
		std::cout << "didn't find WAVE" << std::endl;
		

	if (!MyCompiler::search(in_stream, "fmt", in_stream.tellg()))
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

	
	if (!MyCompiler::search(in_stream, "data", in_stream.tellg()))
		std::cout << "didn't find data" << std::endl;

	//read data size
	uint32_t dataSize;
	in_stream.read((char*) &dataSize, sizeof(uint32_t));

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

	return WAVFile(num_channels, sample_rate, bits_per_sample, dataSize, format);
}

void Sound::loadBuffer(std::ifstream& in_stream, ALuint buffer)
{
	//buffer size
	unsigned int bufferSize = maxBufferSize;
	if(maxBufferSize == 0)
		bufferSize = fileData.data_size / buffers.size();

	//read actuall data
	uint8_t* data = new uint8_t[bufferSize];
	in_stream.read((char*)data, sizeof(uint8_t) * bufferSize);
	std::streamsize bytes_read = in_stream.gcount();

	//insert data into buffer
	alBufferData(buffer, fileData.format, data, bytes_read, fileData.sample_rate);

	//free data memory
	delete[] data;
}

void Sound::fillAllBuffers()
{
	std::ifstream in_stream;
	in_stream.open(soundName, std::ios::in | std::ios::binary);

	//check if file is open
	if (!in_stream.is_open())
	{
		std::cout << "couldn't open " << soundName << std::endl;
		return;
	}

	//load each buffer
	for (ALuint buffer : buffers)
	{
		loadBuffer(in_stream, buffer);
	}

	//attach buffers to source
	if (buffers.size() == 1)
	{
		alSourcei(source, AL_BUFFER, buffers[0]);
	}
	else
	{
		alSourceQueueBuffers(source, buffers.size(), buffers.data());
	}

	//close stream
	in_stream.close();
}

//this is a detached thread
void Sound::streamLoader()
{
	if (maxBufferSize == 0)
		return;

	std::ifstream in_stream;
	in_stream.open(soundName, std::ios::in | std::ios::binary);

	//check if file is open
	if (!in_stream.is_open())
	{
		std::cout << "couldn't open " << soundName << std::endl;
		return;
	}

	//skip to start of data
	in_stream.seekg(36);
	if (!MyCompiler::search(in_stream, "data", in_stream.tellg()))
	{
		std::cout << "didn't find DATA" << std::endl;
		return;
	}
	in_stream.seekg(sizeof(uint16_t), std::ios::cur);
	in_stream.seekg(buffers.size() * maxBufferSize, std::ios::cur);

	ALint queuedBuffers;;
	alGetSourcei(source, AL_BUFFERS_QUEUED, &queuedBuffers);

	while (queuedBuffers > 0 )
	{
		ALint processedBuffers;
		alGetSourcei(source, AL_BUFFERS_PROCESSED, &processedBuffers);

		if (processedBuffers > 0)
		{
			//unload processed buffers
			std::vector<ALuint> processedBuffersList;
			processedBuffersList.resize(processedBuffers);
			alSourceUnqueueBuffers(source, processedBuffers, processedBuffersList.data());
			
			//reload buffers if hasn't reached end of file
			if(!in_stream.eof())
			{
				for (ALuint buffer : processedBuffersList)
				{
					loadBuffer(in_stream, buffer);
				}

				//add to queue
				alSourceQueueBuffers(source, processedBuffers, processedBuffersList.data());
			}

		}
		
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
		alGetSourcei(source, AL_BUFFERS_QUEUED, &queuedBuffers);
	}

	//close stream
	in_stream.close();

	//refill buffers
	fillAllBuffers();
	readyToStream = true;

}
