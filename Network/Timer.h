#pragma once

class Timer
{
	int timer;
	int cooldown;

	Timer(int cooldown);
	bool step();
	void reset();
};