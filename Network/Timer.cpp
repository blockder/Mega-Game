#include"Timer.h"

Timer::Timer()
{
	time = 0;
	duration = 0;
}
Timer::Timer(int duration)
{
	this->duration = duration;
	time = duration;
}

bool Timer::step()
{
	if(time > 0)
	{
		time--;
		return true;
	}
	return false;
}

void Timer::reset()
{
	this->time = duration;
}