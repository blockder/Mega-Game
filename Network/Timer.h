#pragma once

class Timer
{
public:
	int time;
	int duration;

	Timer();
	Timer(int duration);
	bool step();
	void reset();
};