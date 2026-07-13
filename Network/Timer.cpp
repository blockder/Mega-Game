#include"Timer.h"

Timer::Timer(int cooldown)
{
	this->cooldown = cooldown;
	timer = 0;
}

bool Timer::step()
{
	if(timer > 0)
	{
		timer--;
		return true;
	}
	return false;
}

void Timer::reset()
{
	this->timer = cooldown;
}